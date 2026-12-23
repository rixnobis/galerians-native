math.randomseed(966)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(0x801acba4)[0] = math.random(1, 0x7fffffff)
    return 'any'
end
