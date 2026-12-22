math.randomseed(180)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x801c1778 + case % 4 * 6336
    for i = 0, 1583 do memory.u32(gpr[4])[i] = math.random(0, 0x7fffffff) * 2 + 1 end
    memory.u32(0x801c1760)[0], memory.u32(0x801c1760)[1] = 5, 6
    return 'random actor'
end
