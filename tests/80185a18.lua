math.randomseed(874)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 0, 4 do memory.u32(0x801e2278)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
