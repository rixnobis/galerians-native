math.randomseed(842)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(0x80010000)[5] = math.random(0, 0x7fffffff)
    gpr[4] = 0x80010000
    return 'any'
end
