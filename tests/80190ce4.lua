math.randomseed(973)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = 5, 6
    return 'any'
end
