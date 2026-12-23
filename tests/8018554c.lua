math.randomseed(871)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4], gpr[5] = 0x80010000 + math.random(0, 40) * 4, math.random(8, 10000) * 4
    memory.u32(tonumber(gpr[4]))[0] = math.random(0, 0x7fffffff)
    return 'any'
end
