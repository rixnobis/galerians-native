math.randomseed(884)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010100
    for i = 0, 2 do memory.s16(0x80010000)[i] = math.random(-8192, 8192) end
    return 'any'
end
