math.randomseed(841)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 0, 3 do memory.u32(0x801acaac)[i] = math.random(0, 0x7fffffff) end
    gpr[4] = math.random(0, 2)
    return 'any'
end
