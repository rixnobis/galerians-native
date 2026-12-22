math.randomseed(207)
return function(case, gpr, memory)
    if case > 200 then return end
    for i = 0, 31 do memory.u32(0x801c00f0)[i] = math.random(0, 0x7fffffff) end
    for i = 0, 63 do memory.u32(0x801c1468)[i] = math.random(0, 0x7fffffff) end
    gpr[4], gpr[5] = math.random(0, 100), math.random(0, 12) + math.random(0, 1) * 0x30000
    return 'any'
end
