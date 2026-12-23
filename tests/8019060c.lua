math.randomseed(827)
-- The drive is one that only writes down what it is told, and what is called when something is done writes down its argument, and counts.
local WHEN = 0x80010800
local function put(memory, at, words) for i, word in ipairs(words) do memory.u32(at)[i - 1] = word end end
local function machine(memory)
    -- CdControlF: lui $t0, 0x8001; sw $a0, 512($t0); sw $a1, 516($t0); beqz $a1, +4; addiu $v0, $zero, 1; lw $t1, 0($a1); nop; sw $t1, 520($t0); jr $ra; nop
    put(memory, 0x80173328, { 0x3c088001, 0xad040200, 0xad050204, 0x10a00004, 0x24020001, 0x8ca90000, 0, 0xad090208, 0x03e00008, 0 })
    -- lui $t0, 0x8001; lw $t1, 260($t0); sw $a0, 256($t0); addiu $t1, $t1, 1; jr $ra; sw $t1, 260($t0)
    put(memory, WHEN, { 0x3c088001, 0x8d090104, 0xad040100, 0x25290001, 0x03e00008, 0xad090104 })
    -- setStreamVolume, 80165764h: lui $t0, 0x8001; jr $ra; sw $a0, 768($t0)
    put(memory, 0x80165764, { 0x3c088001, 0x03e00008, 0xad040300 })
    -- CdReady, 80173184h: nothing came. CdLastCom, 80173060h.
    put(memory, 0x80173184, { 0x03e00008, 0x00001021 })
    put(memory, 0x80173060, { 0x03e00008, 0x24020001 })
end
local function group(n) return 0x801eb6e8 + n * 112 end
-- Groups of commands, of which some wait. Returns the number of the one that is being done.
local function groups(memory)
    machine(memory)
    local first, waiting = math.random(0, 15), math.random(0, 3)
    for n = 0, 15 do
        local g = memory.u32(group(n))
        g[0], g[1], g[2], g[3] = math.random(0, 3), 0, math.random(0, 3), math.random(0, 2) > 0 and WHEN or 0
        for i = 0, 7 do
            local parameter = math.random(0, 1) * math.random(1, 0x7fffffff)
            g[4 + i * 3], g[5 + i * 3], g[6 + i * 3] = math.random(1, 27), parameter, math.random(0, 1) * WHEN
        end
    end
    local next, last = (first + 1) % 16, (first + 1 + waiting) % 16
    memory.u32(group(first))[1] = math.random(0, tonumber(memory.u32(group(first))[0]))
    memory.u32(group(last))[0] = 0
    memory.u32(0x801acb8c)[0], memory.u32(0x801acb90)[0] = next, last
    memory.u32(0x801acb88)[0], memory.u32(0x801acb84)[0], memory.u32(0x801acb94)[0] = group(first), group(last), math.random(0, 1)
    memory.s32(0x801acba8)[0], memory.s32(0x801acba4)[0] = math.random(-1, 1) * 128, math.random(0, 1) * 128
    return first
end
-- What is asked for, what is being done, and how far that is.
local function sound(memory)
    for i = 0, 3 do memory.u32(0x801eb6c8)[i], memory.u32(0x801eb6d8)[i] = math.random(0, 300000), math.random(0, 300000) end
    memory.u32(0x801eb6c8)[0], memory.u32(0x801eb6d8)[0] = math.random(0, 4), math.random(0, 4)
    memory.u32(0x801eb6d4)[0] = math.random(0, 1) == 0 and 255 or math.random(0, 7)
    memory.u32(0x801acb68)[0], memory.u32(0x801acb7c)[0], memory.u32(0x801acb80)[0] = math.random(0, 1), math.random(0, 3) == 0 and 1 or 0, math.random(0, 7)
    memory.u32(0x801acb98)[0], memory.u32(0x801acb70)[0], memory.u32(0x801acb6c)[0] = math.random(0, 255), math.random(0, 0x7fff), math.random(0, 0x7fff)
    memory.u32(0x801acb9c)[0] = 0
end
local FIRST, NONE, HEAD = 0x801ebe28, 0x801ebde8, 0x801acbac
-- Some of the streams, one behind the other in any order.
local function streams(memory, n, list)
    local order = {}
    for i = 0, 31 do memory.s32(FIRST + i * 64)[8] = -1 end
    for i = 0, n - 1 do table.insert(order, math.random(1, i + 1), FIRST + i * 64) end
    if math.random(0, 3) == 0 then table.insert(order, math.random(1, n + 1), NONE) end
    local before = HEAD
    memory.u32(HEAD)[0] = 0
    for _, at in ipairs(order) do
        memory.u32(before)[0] = at
        memory.u32(at)[0], memory.u32(at)[1], memory.u32(at)[2] = 0, before, list()
        memory.u32(at)[5], memory.u32(at)[8] = math.random(0, 0xffff), at == NONE and 0xffffffff or (at - FIRST) / 64
        before = at
    end
    memory.u32(0x801acb48)[0] = n
    return order
end
return function(case, gpr, memory)
    if case > 100 then return end
    groups(memory)
    sound(memory)
    memory.u32(0x801acb4c)[0], memory.u32(0x801acb2c)[0], memory.u16(0x801acb38)[0], memory.u32(0x801acb78)[0] = math.random(0, 2) == 0 and 1 or 0, math.random(0, 1), math.random(0, 1), math.random(1, 2)
    local list, other, pieces = 0x80010900, 0x80010980, 0x80010a00
    memory.u32(list)[0], memory.u32(list)[3], memory.u32(other)[0], memory.u32(other)[3] = 1, pieces, 0, pieces
    for i = 0, 29 do memory.u32(pieces)[i] = math.random(0, 300000) end
    for _, stream in ipairs(streams(memory, math.random(0, 6), function() return math.random(0, 5) > 0 and list or other end)) do memory.u16(stream)[19] = math.random(0, 9) end
    return 'any'
end, nil, {
    -- sendPlay gives two bytes and addCommand copies four, into the first command of a group. The other two are left over on the stack.
    leftover = function(address)
        local at = address - 0x801eb6e8
        return at >= 0 and at < 16 * 112 and (at % 112 == 22 or at % 112 == 23)
    end,
}
