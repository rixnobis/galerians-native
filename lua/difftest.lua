-- Runs the original function and its port from the same captured states and compares what they leave.
--   GAL_FUNCTION  "<entry hex> <instruction count> <stack used>"    GAL_CAPTURES  their directory
-- Needs -interpreter, and no disc: the captures are the whole machine as far as code that only
-- touches memory can tell, and nonRamAccesses says when that is not so. A few library functions are calls into the BIOS; for those it has to be the
-- BIOS the captures were made with, in $BIOS.
--
-- A port can call library code in the guest; this runs it and hands the result back. Its registers are the ones the port gives and nothing else: what
-- library code leaves in the GTE doesn't last until the next call.
--
-- When tests/<entry>.lua exists it returns a function that makes up inputs the session never had: it is called
-- with a case number, the registers and an accessor for the words of the first captured state, changes them, and returns a label, or
-- nil when it is done. Those cases are counted apart, under "made up".
--
-- What is compared: v0 when the port says it returns something, all of RAM and all of the scratchpad. What
-- is not: the stack below the caller's, the function's own and that of what it calls, which is dead on return, and the four words above the
-- caller's $sp, which o32 gives to the callee to scribble on.
local ffi = require 'ffi'
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path

local function main()
    local native = require 'native'
    local entryText, _, frameText = os.getenv('GAL_FUNCTION'):match('^(%x+)%s+(%d+)%s+(%d+)$')
    local entry, frame = tonumber(entryText, 16), tonumber(frameText)
    local port = assert(native.byAddress[entry], 'no port registered at ' .. entryText)
    local ram, scratch, regs = PCSX.getMemPtr(), PCSX.getScratchPtr(), PCSX.getRegisters()
    local SIZE = 0x200400
    local initial, original = ffi.new('uint8_t[?]', SIZE), ffi.new('uint8_t[?]', SIZE)

    -- A machine that has not booted has its caches isolated, and drops every store. This is what the
    -- BIOS does about it.
    PCSX.Assembler.New():parse [[
        lui   $t0, 0x0001
        ori   $t0, $t0, 0xe988
        lui   $at, 0xfffe
        sw    $t0, 0x130($at)
        jr    $ra
        nop
    ]]:compileToMemory(ram, 0x80010000, 0x80000000)
    PCSX.invalidateCache()
    assert(not PCSX.callGuest({ pc = 0x80010000 }).storesDropped)
    -- Nor has it switched the GTE on.
    regs.CP0.r[12] = bit.bor(regs.CP0.r[12], 0x40000000)

    local function reset()
        ffi.copy(ram, initial, 0x200000)
        ffi.copy(scratch, initial + 0x200000, 0x400)
        PCSX.invalidateCache()
    end

    -- Starting a task saves $s0 to $s7 on its stack, and in the original those hold what its compiler had put there. A port has none of that, and a
    -- new task has no use for it. So those 32 bytes are taken from the original.
    local START_TASK, TASK_STACKS = 0x801851e8, 0x801d3198
    local function forgetRegisters(task)
        local at = (TASK_STACKS + task * 4096 - 48) % 0x200000
        ffi.copy(ram + at, original + at, 32)
    end

    -- The same goes for the library function that has a running task call something: each task has a list of places for that, 576 bytes apart, and what
    -- comes back is the task and the place.
    local CALL_IN_TASK, TASKS = 0x80184d00, 0x801d2158
    local function forgetCallRegisters(result)
        local task, place = bit.rshift(result, 16), bit.band(result, 0xffff)
        local list = ffi.cast('uint32_t*', original + (TASKS + task * 4) % 0x200000)[0]
        local at = (tonumber(list) - 56 - place * 576 - 48) % 0x200000
        ffi.copy(ram + at, original + at, 32)
    end

    -- First difference between the machine and the original's result, outside of dead stack.
    local function difference(sp)
        local low, high = sp % 0x200000 - frame, sp % 0x200000 + 16
        local onScratch = bit.band(sp, 0x1fffffff) >= 0x1f800000
        if ffi.C.memcmp(ram, original, 0x200000) == 0 and ffi.C.memcmp(scratch, original + 0x200000, 0x400) == 0 then
            return
        end
        for i = 0, 0x1fffff do
            if ram[i] ~= original[i] and (onScratch or i < low or i >= high) then
                return string.format('%08x is %02x, original left %02x', 0x80000000 + i, ram[i], original[i])
            end
        end
        if onScratch then low, high = sp % 0x400 - frame, sp % 0x400 + 16 end
        for i = 0, 0x3ff do
            if scratch[i] ~= original[0x200000 + i] and (not onScratch or i < low or i >= high) then
                return string.format('scratchpad %03x is %02x, original left %02x', i, scratch[i],
                    original[0x200000 + i])
            end
        end
    end

    local impure = 0
    local gpr, cop2 = ffi.new('uint32_t[34]'), ffi.new('uint32_t[64]')
    local function load(n)
        local f = io.open(string.format('%s/%08x.%03d.state', os.getenv('GAL_CAPTURES'), entry, n), 'rb')
        if not f then return false end
        ffi.copy(gpr, f:read(34 * 4), 34 * 4)
        ffi.copy(cop2, f:read(64 * 4), 64 * 4)
        ffi.copy(initial, f:read(SIZE), SIZE)
        f:close()
        return true
    end

    -- Calls guest code. callGuest lowers $sp by the 16 bytes the caller owes the callee, and what comes in here has them already. It also
    -- wants $sp on a multiple of eight, which not all of the game respects: then a stub sets the real one on the way in.
    local function callGuest(pc, args, sp, stub)
        local top = sp + 16
        if sp % 8 ~= 0 then
            stub[0] = bit.bor(0x3c010000, bit.rshift(sp, 16))                       -- lui   $at, high
            stub[1] = bit.bor(0x34210000, bit.band(sp, 0xffff))                     -- ori   $at, $at, low
            stub[2] = bit.bor(0x08000000, bit.rshift(bit.band(pc, 0x0fffffff), 2))  -- j     pc
            stub[3] = 0x0020e825                                                    -- move  $sp, $at
            pc, top = 0x80017f00, 0x80017f00
        end
        PCSX.invalidateCache()
        return PCSX.callGuest { pc = pc, args = args, sp = top, cycles = 1000000000 }
    end

    -- Runs what a port asked the guest for, which is library code, and resumes the port. Returns what went wrong, if anything did.
    local hardware = 0
    local STUBS, TRAMPOLINE = 16 * 4, 0x80017f10
    local kept, guestCalls = ffi.new('uint8_t[?]', STUBS), 0
    -- The same goes for a port that asks the library again and again. Once a call has left all of RAM as it was, the same call right after it gives the same answer,
    -- so of a long row of them only one in 65536 is really made, to see that this still holds.
    local last = { row = 0 }
    local before = ffi.new('uint8_t[?]', 0x200000)
    local function service(step)
        -- A port that polls for something an interrupt brings lets the guest run in between, by calling a function of the game that does nothing. No interrupt
        -- comes here, so the port asks until it gives up, and there is no point in running the nothing every time.
        local empty = ffi.cast('uint32_t*', ram + tonumber(step[0].pc) % 0x200000)
        if empty[0] == 0x03e00008 and empty[1] == 0 then
            native.lib.galResume(step[0].fiber, step[0].arguments[0], step[0].arguments[3], step)
            return native.fault()
        end
        local s, stub = step[0], ffi.cast('uint32_t*', ram + 0x17f00)
        local again = last.pc == s.pc and last.sp == s.sp
        for i = 0, 3 do again = again and last[i] == s.arguments[i] end
        last.row = again and last.row + 1 or 0
        if last.row > 2 and last.idle and last.row % 65536 ~= 0 then
            native.lib.galResume(s.fiber, last.v0, last.a3, step)
            return native.fault()
        end
        last.pc, last.sp = s.pc, s.sp
        for i = 0, 3 do last[i] = s.arguments[i] end
        if last.row > 0 then ffi.copy(before, ram, 0x200000) end
        ffi.copy(kept, stub, STUBS)
        local args = { tonumber(s.arguments[0]), tonumber(s.arguments[1]), tonumber(s.arguments[2]), tonumber(s.arguments[3]) }
        -- By way of a few instructions that keep $a3, which some callers hand on.
        for i, code in ipairs {
            0x3c018001, 0xac3f7f38,                                                          -- lui $at, 0x8001; sw $ra, 0x7f38($at)
            bit.bor(0x0c000000, bit.rshift(bit.band(tonumber(s.pc), 0x0fffffff), 2)), 0,     -- jal; nop
            0x3c018001, 0xac277f3c, 0x8c3f7f38, 0, 0x03e00008, 0,                            -- lui $at; sw $a3, 0x7f3c($at); lw $ra; nop; jr $ra; nop
        } do stub[3 + i] = code end
        local r = callGuest(TRAMPOLINE, args, tonumber(s.sp), stub)
        local a3 = stub[15]
        ffi.copy(stub, kept, STUBS)
        guestCalls = guestCalls + 1
        if r.status ~= 'returned' then return string.format('guest code at %08x ended with %s', s.pc, r.status) end
        if tonumber(s.pc) == START_TASK and r.v0 > 0 and r.v0 < 16 then forgetRegisters(r.v0) end
        if tonumber(s.pc) == CALL_IN_TASK and r.v0 ~= 0 then forgetCallRegisters(tonumber(r.v0)) end
        if r.nonRamAccesses ~= 0 then hardware = hardware + 1 end
        last.idle, last.v0, last.a3 = last.row > 0 and ffi.C.memcmp(before, ram, 0x200000) == 0, r.v0, a3
        native.lib.galResume(s.fiber, r.v0, a3, step)
        return native.fault()
    end

    -- The one thing of the hardware that is compared: the main volume of the SPU, both sides, for the function that does nothing but set it. It starts every
    -- run as zero. Both of these leave a stub in RAM, so they go before a reset or after the comparison.
    local function guestStub(...)
        local stub = ffi.cast('uint32_t*', ram + 0x17f00)
        for i, code in ipairs { ... } do stub[i - 1] = code end
        PCSX.invalidateCache()
        return PCSX.callGuest { pc = 0x80017f00, args = {}, sp = 0x80017e00, cycles = 1000 }.v0
    end
    local function clearVolume() guestStub(0x3c081f80, 0x03e00008, 0xad001d80) end         -- lui $t0, 0x1f80; jr $ra; sw $zero, 0x1d80($t0)
    local function volume() return guestStub(0x3c081f80, 0x8d021d80, 0x03e00008, 0) end    -- lui $t0, 0x1f80; lw $v0, 0x1d80($t0); jr $ra; nop

    -- Runs the three arms from what gpr, cop2 and initial hold.
    local function run(tally, name)
        clearVolume()
        ffi.copy(regs.GPR.r, gpr, 34 * 4)
        ffi.copy(regs.CP2D.r, cop2, 32 * 4)
        ffi.copy(regs.CP2C.r, cop2 + 32, 32 * 4)
        local sp = tonumber(gpr[29])

        reset()
        local r = callGuest(entry, { tonumber(gpr[4]), tonumber(gpr[5]), tonumber(gpr[6]), tonumber(gpr[7]) }, sp,
            ffi.cast('uint32_t*', ram + 0x17f00))
        ffi.copy(ram + 0x17f00, initial + 0x17f00, 16)
        if r.status ~= 'returned' then error(string.format('%s: the original ended with %s', name, r.status)) end
        if r.nonRamAccesses ~= 0 then impure = impure + 1 end
        ffi.copy(original, ram, 0x200000)
        ffi.copy(original + 0x200000, scratch, 0x400)
        local originalVolume = volume()

        for i, arm in ipairs(tally) do
            clearVolume()
            reset()
            local step = ffi.new('GalStep[1]')
            last = { row = 0 }
            native.fault()
            native.lib.galStart(entry, i - 1, gpr + 4, sp, step)
            local why = native.fault()
            while not why and step[0].done == 0 do why = service(step) end
            if not why and port.returnsValue and tonumber(step[0].v0) ~= r.v0 then
                why = string.format('v0 is %08x, original returned %08x', step[0].v0, r.v0)
            end
            why = why or difference(sp)
            local left = volume()
            if not why and left ~= originalVolume then why = string.format('main volume is %08x, original left %08x', left, originalVolume) end
            if why then
                arm.fail = arm.fail + 1
                arm.first = arm.first or name .. ': ' .. why
            else
                arm.pass = arm.pass + 1
            end
        end
    end

    local function report(tally, what)
        for _, arm in ipairs(tally) do
            print(string.format('DIFF %08x %s %s, %s: %d pass, %d fail%s', entry, port.name, arm.name, what, arm.pass,
                arm.fail, arm.first and (', first ' .. arm.first) or ''))
        end
    end
    local function newTally()
        return { { name = 'port', pass = 0, fail = 0 }, { name = 'broken', pass = 0, fail = 0 } }
    end

    local tally, states = newTally(), 0
    while load(states + 1) do
        states = states + 1
        run(tally, 'state ' .. states)
    end
    if states == 0 then error('no captured state for ' .. entryText) end
    report(tally, 'captured')

    local made = newTally()
    local chunk = loadfile(string.format('%s/tests/%08x.lua', os.getenv('GAL_ROOT'), entry))
    if chunk then
        local make, labels = chunk(), {}
        assert(load(1))
        local pristine = ffi.new('uint8_t[?]', SIZE)
        local registers = ffi.new('uint32_t[34]')
        ffi.copy(pristine, initial, SIZE)
        ffi.copy(registers, gpr, 34 * 4)
        local function at(ctype)
            return function(address)
                local onScratch = bit.band(address, 0x1fffffff) >= 0x1f800000
                return ffi.cast(ctype .. '*', initial + (onScratch and 0x200000 + address % 0x400 or address % 0x200000))
            end
        end
        local memory = { s32 = at 'int32_t', u32 = at 'uint32_t', s16 = at 'int16_t', u16 = at 'uint16_t', u8 = at 'uint8_t' }
        local case = 1
        while true do
            ffi.copy(initial, pristine, SIZE)
            ffi.copy(gpr, registers, 34 * 4)
            local label = make(case, gpr, memory)
            if not label then break end
            labels[label] = (labels[label] or 0) + 1
            run(made, string.format('case %d (%s)', case, label))
            case = case + 1
        end
        report(made, 'made up')
        for label, times in pairs(labels) do print(string.format('DIFF   %5d %s', times, label)) end
    end
    if guestCalls > 0 then print(string.format('DIFF %08x: %d library calls made for the ports', entry, guestCalls)) end
    if impure > 0 then print(string.format('DIFF %08x: %d states reached hardware, %d library calls of the ports did', entry, impure, hardware)) end
    -- What library code does to the hardware isn't compared, but for the main volume. Anything else has no business there.
    if hardware > 0 then impure = 0 end
    local failures = tally[1].fail + made[1].fail
    local caught = tally[2].fail + made[2].fail > 0
    local good = failures == 0 and caught and impure == 0
    print(string.format('RESULT %08x %s states %d%s', entry, failures == 0 and 'PASS' or 'FAIL', states,
        not caught and ' BROKEN PORT NOT CAUGHT' or ''))
    return good and 0 or 1
end

ffi.cdef 'int memcmp(const void*, const void*, size_t);'
local ok, result = xpcall(main, debug.traceback)
if not ok then print('DIFFTEST ERROR ' .. tostring(result)) end
PCSX.quit(ok and result or 2)
