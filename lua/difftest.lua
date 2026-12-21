-- Runs the original function and its port from the same captured states and compares what they leave.
--   GAL_FUNCTION  "<entry hex> <instruction count> <stack frame size>"    GAL_CAPTURES  their directory
-- Needs -interpreter, and no BIOS or disc: the captures are the whole machine as far as code that only
-- touches memory can tell, and nonRamAccesses says when that is not so.
--
-- What is compared: v0 when the port says it returns something, all of RAM and all of the scratchpad. What
-- is not: the function's own stack frame, which is dead on return, and the four words above the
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

    local function reset()
        ffi.copy(ram, initial, 0x200000)
        ffi.copy(scratch, initial + 0x200000, 0x400)
        PCSX.invalidateCache()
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

    local tally = { { name = 'port', pass = 0, fail = 0 }, { name = 'broken', pass = 0, fail = 0 } }
    local states, impure = 0, 0
    while true do
        local name = string.format('%s/%08x.%03d.state', os.getenv('GAL_CAPTURES'), entry, states + 1)
        local f = io.open(name, 'rb')
        if not f then break end
        local registers = f:read(34 * 4)
        local cop2 = f:read(64 * 4)
        ffi.copy(initial, f:read(SIZE), SIZE)
        f:close()
        states = states + 1

        local gpr = ffi.new('uint32_t[34]')
        ffi.copy(gpr, registers, 34 * 4)
        ffi.copy(regs.GPR.r, registers, 34 * 4)
        ffi.copy(regs.CP2D.r, cop2, 32 * 4)
        ffi.copy(regs.CP2C.r, ffi.cast('const char*', cop2) + 32 * 4, 32 * 4)
        local sp = tonumber(gpr[29])

        reset()
        -- callGuest lowers $sp by the 16 bytes the caller owes the callee; the capture already has them.
        local r = PCSX.callGuest {
            pc = entry,
            args = { tonumber(gpr[4]), tonumber(gpr[5]), tonumber(gpr[6]), tonumber(gpr[7]) },
            sp = sp + 16,
            cycles = 20000000,
        }
        if r.status ~= 'returned' then error(string.format('%s: the original ended with %s', name, r.status)) end
        if r.nonRamAccesses ~= 0 then impure = impure + 1 end
        ffi.copy(original, ram, 0x200000)
        ffi.copy(original + 0x200000, scratch, 0x400)

        for i, arm in ipairs(tally) do
            reset()
            local step = ffi.new('GalStep[1]')
            native.fault()
            native.lib.galStart(entry, i - 1, gpr + 4, sp, step)
            local why = native.fault()
            if not why and step[0].done == 0 then why = string.format('called guest code at %08x', step[0].pc) end
            if not why and port.returnsValue and tonumber(step[0].v0) ~= r.v0 then
                why = string.format('v0 is %08x, original returned %08x', step[0].v0, r.v0)
            end
            why = why or difference(sp)
            if why then
                arm.fail = arm.fail + 1
                arm.first = arm.first or string.format('state %d: %s', states, why)
            else
                arm.pass = arm.pass + 1
            end
        end
    end
    if states == 0 then error('no captured state for ' .. entryText) end
    for _, arm in ipairs(tally) do
        print(string.format('DIFF %08x %s %s: %d pass, %d fail%s', entry, port.name, arm.name, arm.pass, arm.fail,
            arm.first and (', first ' .. arm.first) or ''))
    end
    if impure > 0 then print(string.format('DIFF %08x: %d states reached hardware', entry, impure)) end
    local good = tally[1].fail == 0 and tally[2].fail > 0 and impure == 0
    print(string.format('RESULT %08x %s states %d%s', entry, tally[1].fail == 0 and 'PASS' or 'FAIL', states,
        tally[2].fail == 0 and ' BROKEN PORT NOT CAUGHT' or ''))
    return good and 0 or 1
end

ffi.cdef 'int memcmp(const void*, const void*, size_t);'
local ok, result = xpcall(main, debug.traceback)
if not ok then print('DIFFTEST ERROR ' .. tostring(result)) end
PCSX.quit(ok and result or 2)
