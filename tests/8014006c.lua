math.randomseed(211)
return function(case, gpr, memory)
    if case > 200 then return end
    memory.u32(gpr[4] + 0x1858)[0] = math.random(0, 0x7fffffff)
    memory.u16(gpr[4] + 0x185c)[0] = math.random(1, 60)
    return 'any'
end
