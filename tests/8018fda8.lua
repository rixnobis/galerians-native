math.randomseed(732)
return function(case, gpr, memory)
    if case > 10 then return end
    for i = 0, 40 do memory.u32(0x801acb2c)[i] = math.random(0, 0x7fffffff) end
    memory.u32(0x801eb6e8)[0] = 3
    return 'any'
end
