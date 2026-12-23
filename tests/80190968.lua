math.randomseed(971)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(0x801acb3c)[0] = math.random(0, 2)
    return 'any'
end
