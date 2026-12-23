-- Compares src/gte.h with the GTE of the machine: the same registers and the same command in both, and then all registers a program can read. Prints how many cases differed for each command.
local ffi = require 'ffi'
local bit = require 'bit'
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path

local COMMANDS = {
    { 0x180001, 'RTPS' }, { 0x280030, 'RTPT' }, { 0x1400006, 'NCLIP' }, { 0x158002d, 'AVSZ3' }, { 0x168002e, 'AVSZ4' }, { 0x170000c, 'OP' }, { 0x178000c, 'OP, 12 bits less' },
    { 0x108041b, 'NCCS' }, { 0x118043f, 'NCCT' },
    { 0x480012, 'MVMVA, vector 0 and translation' }, { 0x486012, 'MVMVA, vector 0' }, { 0x49e012, 'MVMVA, IR' }, { 0x41e012, 'MVMVA, IR, all bits' }, { 0x4da412, 'MVMVA, light' },
    { 0x780010, 'DPCS' }, { 0x980011, 'INTPL' }, { 0xa80428, 'SQR' }, { 0xa00428, 'SQR, all bits' }, { 0x680029, 'DPCL' }, { 0xf8002a, 'DPCT' },
}
-- Not written: what is a command of its own, or only for reading. Not compared: what the machine works out when it is read.
local WRITTEN, SKIPPED = {}, { [15] = true, [23] = true, [28] = true, [29] = true, [31] = true }
for i = 0, 30 do if not SKIPPED[i] then table.insert(WRITTEN, i) end end
local GIVEN, FOUND, CODE, STACK = 0x80010000, 0x80010200, 0x80010400, 0x80017000

local function main()
    local native = require 'native'
    local ram, regs = PCSX.getMemPtr(), PCSX.getRegisters()
    -- The BIOS hasn't got as far yet as to let stores through, nor to switch the GTE on.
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
    regs.CP0.r[12] = bit.bor(regs.CP0.r[12], 0x40000000)
    local given, found, code = ffi.cast('uint32_t*', ram + 0x10000), ffi.cast('uint32_t*', ram + 0x10200), ffi.cast('uint32_t*', ram + 0x10400)
    local function run(command)
        local n = 0
        local function put(word) code[n], n = word, n + 1 end
        put(0x3c088001)                                                                      -- lui $t0, 0x8001
        for _, i in ipairs(WRITTEN) do put(0xc9000000 + i * 65536 + i * 4) end               -- lwc2
        for i = 0, 31 do
            put(0x8d090000 + 128 + i * 4) put(0) put(0x48c90000 + i * 2048) put(0) put(0)    -- lw $t1; ctc2
        end
        put(command and 0x4a000000 + command or 0) put(0) put(0)
        for i = 0, 31 do put(0x48090000 + i * 2048) put(0) put(0) put(0xad090200 + i * 4) end        -- mfc2 $t1; sw
        for i = 0, 31 do put(0x48490000 + i * 2048) put(0) put(0) put(0xad090280 + i * 4) end        -- cfc2 $t1; sw
        put(0x03e00008) put(0)
        PCSX.invalidateCache()
        local r = PCSX.callGuest { pc = CODE, args = {}, sp = STACK, cycles = 20000 }
        assert(r.status == 'returned', r.status)
        -- It puts the clock back, and the GTE would still be busy from before.
        regs.cycle = regs.cycle + r.cycles
    end
    -- Anything, small numbers, and the largest and smallest there are.
    local function number(kind)
        local n = math.random(0, 9)
        if kind == 1 and n < 8 then return bit.bor(bit.band(math.random(-300, 300), 0xffff), bit.lshift(math.random(-300, 300), 16)) end
        if kind == 2 and n < 8 then return bit.bor(bit.band(math.random(-4096, 4096), 0xffff), bit.lshift(math.random(-4096, 4096), 16)) end
        if n == 0 then return 0 elseif n == 1 then return 0x7fff7fff elseif n == 2 then return bit.tobit(0x80008000) end
        return bit.tobit(math.random(0, 0xffff) * 65536 + math.random(0, 0xffff))
    end
    local mine = ffi.new('uint32_t[64]')
    math.randomseed(1)
    local failures, cases = 0, tonumber(os.getenv('GAL_CASES') or '4000')
    for _, command in ipairs(COMMANDS) do
        local differ, first = 0
        for case = 1, cases do
            local kind = case % 3
            for i = 0, 63 do given[i] = number(kind) end
            if kind > 0 then
                -- What a game would have: a place in front of the eye and a screen some hundred pixels away.
                for i = 37, 39 do given[i] = math.random(-3000, 8000) end
                given[58] = math.random(100, 1000)
            end
            run(nil)
            assert(found[0] == given[0] and found[37] == given[37], 'the registers were not set')
            ffi.copy(mine, found, 256)
            run(command[1])
            native.lib.galGte(mine)
            native.lib.galGteCommand(command[1])
            local why = native.fault()
            for i = 0, 63 do
                if not why and not SKIPPED[i] and mine[i] ~= found[i] then why = string.format('register %d is %08x, the machine has %08x', i, mine[i], found[i]) end
            end
            if why then
                differ = differ + 1
                first = first or string.format('case %d: %s', case, why)
            end
        end
        failures = failures + differ
        print(string.format('GTE %07x %s: %d of %d differ%s', command[1], command[2], differ, cases, first and ', first ' .. first or ''))
    end
    return failures == 0 and 0 or 1
end

local ok, result = xpcall(main, debug.traceback)
if not ok then print('GTE TEST ERROR ' .. tostring(result)) end
PCSX.quit(ok and result or 2)
