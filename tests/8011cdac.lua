math.randomseed(175)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4], gpr[5], gpr[6] = math.random(0, 127), math.random(-1, 40) % 0x100000000, math.random(0, 9)
    if case % 5 == 0 then gpr[5] = 0 end
    for i = 0, 4 do memory.s16(0x801acc40)[i] = math.random(0, 127) end
    return gpr[5] == 0 and 'at once' or 'steps'
end
