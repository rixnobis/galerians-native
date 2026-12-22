math.randomseed(203)
return function(case, gpr, memory)
    if case > 1000 then return end
    local actors, needs, has = 0x801c1778, memory.s16(0x80191eb8), memory.s16(0x801bfce8)
    gpr[4] = actors + case % 4 * 6336
    memory.s16(gpr[4] + 4)[0] = math.random(2, 6)
    for i = 0, 3 do
        has[i] = needs[math.random(1, 6)]
        for offset = 0x1834, 0x1850, 4 do memory.u32(actors + i * 6336 + offset)[0] = math.random(0, 0x7fffffff) end
    end
    return 'any'
end
