math.randomseed(739)
-- A list of some things, 16 bytes apart, and what is before the first one.
local LIST = 0x80010000
local function list(memory, n)
    local order = {}
    for i = 1, 8 do table.insert(order, math.random(1, i), LIST + i * 16) end
    order[0] = LIST
    for i = 0, n do
        memory.u32(order[i])[0], memory.u32(order[i])[1] = i < n and order[i + 1] or 0, i > 0 and order[i - 1] or 0
        memory.u32(order[i])[2] = math.random(0, 3)
    end
    return order
end
return function(case, gpr, memory)
    if case > 60 then return end
    local n = math.random(0, 7)
    gpr[4], gpr[5], gpr[6] = memory.u32(list(memory, n)[0])[0], 0x80010800, math.random(1, 9)
    -- What it calls writes the second argument into the thing. Its answer is what the thing has at +8. Every second time it takes the thing out of the list as well.
    local code = { 0xac85000c, 0x8c820008, 0x03e00008, 0 }                                     -- sw $a1, 12($a0); lw $v0, 8($a0); jr $ra; nop
    if case % 2 == 0 then
        code = { 0xac85000c, 0x8c820008, 0x8c880004, 0x8c890000, 0, 0xad090000, 0x11200002, 0, 0xad280004, 0x03e00008, 0 }
        -- lw $t0, 4($a0); lw $t1, 0($a0); nop; sw $t1, 0($t0); beqz $t1, +2; nop; sw $t0, 4($t1); jr $ra; nop
    end
    for i, word in ipairs(code) do memory.u32(0x80010800)[i - 1] = word end
    return case % 2 == 0 and 'takes them out' or 'leaves them'
end
