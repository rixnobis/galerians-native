math.randomseed(355)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4], gpr[6] = math.random(0, 3), math.random(0, 8)
    memory.s16(0x80193250)[0] = math.random(0, 7)
    return 'number ' .. tonumber(gpr[6])
end
