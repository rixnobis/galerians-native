math.randomseed(204)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x801c1778 + case % 4 * 6336
    for offset = 0x185c, 0x187c, 4 do memory.u32(gpr[4] + offset)[0] = math.random(0, 0x7fffffff) end
    return 'any'
end
