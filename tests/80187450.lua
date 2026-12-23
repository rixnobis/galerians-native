math.randomseed(904)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x80010000
    for i = 0, 9 do memory.u32(0x80010000)[i] = math.random(1, 0x7fffffff) end
    return 'any'
end
