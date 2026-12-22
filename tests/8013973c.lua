math.randomseed(463)
return function(case, gpr, memory)
    if case > 300 then return end
    local page = math.random(0, 3)
    gpr[4], gpr[5] = math.random(0, 500), page
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.u32(0x801c15cc)[0] = 0x80010000
    memory.u16(0x80010000)[2] = math.random(1, 4)
    memory.s16(0x801c15c0)[0], memory.s16(0x801c1578)[0] = math.random(36, 140), math.random(-12, 12)
    return 'page ' .. page
end
