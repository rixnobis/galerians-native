-- The live link between the two halves. The first two words of every ported function become a jump to
-- one stub, which leaves the arguments in a mailbox and stores to 1f802081h, the byte Redux turns
-- into a call to a PCSX.execSlots handler. The handler runs the host function and leaves in the mailbox
-- where the CPU goes next: back to the caller, or into guest code the host function wants called, with
-- $ra on a second stub that traps again. The handler has returned by the time any guest code runs,
-- so the emulator is never re-entered, interrupts and vertical blanks happen as usual, and a ported
-- function reached from inside that guest code is one more trap like any other.
--
-- The mailbox is only live between the stub's first store and its jump. That stretch has no branch in
-- it, and Redux takes interrupts at branches only, so an interrupt can't land there.
local ffi = require 'ffi'
local bit = require 'bit'
local native = require 'native'

local M = { calls = {}, nested = 0, maxDepth = 0, suspended = 0, dropped = 0 }

local SLOT_ENTER, SLOT_RETURN = 0x47, 0x48
local ram = PCSX.getMemPtr()

local function u32(address) return ffi.cast('uint32_t*', ram + bit.band(address, 0x1fffff)) end

-- Restores everything the mailbox carries and leaves. $t9 holds the mailbox.
local leave = [[
    lw    $v0, 0($t9)
    lw    $v1, 4($t9)
    lw    $a0, 8($t9)
    lw    $a1, 12($t9)
    lw    $a2, 16($t9)
    lw    $a3, 20($t9)
    lw    $sp, 24($t9)
    lw    $ra, 28($t9)
    lw    $t8, 32($t9)
    nop
    jr    $t8
    nop
]]

function M.install(base)
    M.mailbox = base
    local hi = bit.rshift(base + 0x8000, 16)
    local lo = bit.band(base, 0xffff)
    if lo >= 0x8000 then lo = lo - 0x10000 end
    local head = string.format([[
        lui   $t9, 0x%x
        addiu $t9, $t9, %d
        sw    $v0, 0($t9)
        sw    $v1, 4($t9)
        sw    $a0, 8($t9)
        sw    $a1, 12($t9)
        sw    $a2, 16($t9)
        sw    $a3, 20($t9)
        sw    $sp, 24($t9)
        sw    $ra, 28($t9)
        sw    $t8, 32($t9)
        lui   $at, 0x1f80
    ]], hi, lo)
    local trap = '    addiu $t7, $zero, %d\n    sb    $t7, 0x2081($at)\n    nop\n'
    M.enter = base + 0x40
    M.comeBack = base + 0x100
    PCSX.Assembler.New():parse(head .. trap:format(SLOT_ENTER) .. leave):compileToMemory(ram, M.enter, 0x80000000)
    PCSX.Assembler.New():parse(head .. trap:format(SLOT_RETURN) .. leave)
        :compileToMemory(ram, M.comeBack, 0x80000000)
    PCSX.invalidateCache()
end

local step = ffi.new('GalStep[1]')
local registers = ffi.new('uint32_t[5]')
-- Suspended host functions, by the stack pointer their guest call was given. The guest hands that same
-- value back on return, whichever thread or interrupt got there first.
local waiting = {}

local function fail(what)
    print('SHIM FAILED ' .. what)
    PCSX.quit(1)
end

-- Turns what the host function did into what the CPU does next.
local function dispatch(frame)
    local box = u32(M.mailbox)
    local bad = native.fault()
    if bad then fail(string.format('%08x %s: %s', frame.entry.address, frame.entry.name, bad)) end
    if step[0].done ~= 0 then
        if frame.entry.returnsValue then box[0] = step[0].v0 end
        box[6] = frame.sp
        box[7] = frame.ra
        box[8] = frame.ra
        return
    end
    frame.fiber = step[0].fiber
    local sp = tonumber(step[0].sp)
    if waiting[sp] then
        -- Somebody stopped the task that one ran in, and another has its stack now. Nobody will come back to it.
        native.lib.galAbandon(waiting[sp].fiber)
        M.suspended = M.suspended - 1
        M.dropped = M.dropped + 1
    end
    waiting[sp] = frame
    M.nested = M.nested + 1
    M.suspended = M.suspended + 1
    if M.suspended > M.maxDepth then M.maxDepth = M.suspended end
    for i = 0, 3 do box[2 + i] = step[0].arguments[i] end
    box[6] = sp
    box[7] = M.comeBack
    box[8] = step[0].pc
end

local function guard(f)
    return function()
        local ok, err = xpcall(f, debug.traceback)
        if not ok then fail(tostring(err)) end
    end
end

PCSX.execSlots[SLOT_ENTER] = guard(function()
    local box = u32(M.mailbox)
    local entry = M.hooked[tonumber(box[8])]
    if not entry then fail(string.format('no function for hook %d', tonumber(box[8]))) end
    M.calls[entry.address] = (M.calls[entry.address] or 0) + 1
    for i = 0, 3 do registers[i] = box[2 + i] end
    -- The stub leaves $s0 alone.
    registers[4] = PCSX.getRegisters().GPR.r[16]
    local frame = { entry = entry, sp = tonumber(box[6]), ra = tonumber(box[7]) }
    native.lib.galStart(entry.address, M.broken and 1 or 0, registers, frame.sp, step)
    dispatch(frame)
end)

PCSX.execSlots[SLOT_RETURN] = guard(function()
    local box = u32(M.mailbox)
    local sp = tonumber(box[6])
    local frame = waiting[sp]
    if not frame then fail(string.format('nothing is waiting on sp %08x', sp)) end
    waiting[sp] = nil
    M.suspended = M.suspended - 1
    native.lib.galResume(frame.fiber, box[0], box[5], step)
    dispatch(frame)
end)

-- Puts the jump over one function, after checking that what sits there is what was ported.
M.hooked = {}
M.saved = {}
function M.hook(address)
    local entry = assert(native.byAddress[address], 'not ported')
    local code = u32(address)
    local index = #M.hooked + 1
    M.hooked[index] = entry
    M.saved[address] = { tonumber(code[0]), tonumber(code[1]), index }
    M.patch(address)
end

function M.patch(address)
    local code = u32(address)
    code[0] = bit.bor(0x08000000, bit.rshift(bit.band(M.enter, 0x0fffffff), 2))  -- j enter
    code[1] = bit.bor(0x24180000, M.saved[address][3])                           -- addiu $t8, $zero, index
    PCSX.invalidateCache()
end

function M.isPatched(address)
    return tonumber(u32(address)[0]) == bit.bor(0x08000000, bit.rshift(bit.band(M.enter, 0x0fffffff), 2))
end

return M
