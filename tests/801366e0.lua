math.randomseed(141)
return function(case, gpr, memory)
    if case > 600 then return end
    local count = math.random(0, 9)
    gpr[6], gpr[7] = 0x80010000, count
    memory.s32(gpr[29] + 16)[0], memory.s32(gpr[29] + 16)[1] = math.random(0, 9), math.random(0, 1)
    local first = math.random(0, 4)
    memory.s16(0x801c1488)[0], memory.s16(0x801c1488)[1] = first, first + math.random(-1, 5)
    memory.s16(0x801c0108)[0] = math.random(0, 3)
    memory.s16(0x801c00e4)[0], memory.s16(0x801c00d4)[0] = math.random(-600, 600), math.random(-600, 600)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    for i = 0, 9 do memory.s16(0x80010000)[i] = math.random(-9, 63) end
    return count >= 6 and 'many' or 'few'
end
