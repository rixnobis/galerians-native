math.randomseed(163)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = case % 3
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.s16(0x801c00b4)[0], memory.s16(0x801c00b4)[1] = math.random(0, 100), math.random(0, 100)
    memory.s16(0x801929ec)[0], memory.s16(0x801929ec)[1] = math.random(1, 200), math.random(1, 130)
    return gpr[4] == 0 and 'window' or 'screen'
end
