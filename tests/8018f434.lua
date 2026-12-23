math.randomseed(726)
return function(case, gpr, memory)
    if case > 10 then return end
    memory.u32(0x801acb30)[0] = math.random(0, 0x7fffffff)
    return 'any'
end
