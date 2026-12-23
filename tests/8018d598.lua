math.randomseed(899)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4] = 0x80010000
    for i = 5, 7 do gpr[i] = math.random(-0x8000, 0x7fff) end
    memory.s32(tonumber(gpr[29]))[4] = math.random(0, 480)
    for i = 0, 5 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
