math.randomseed(142)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5], gpr[6] = 0x80010000, math.random(0, 0x7fffffff), 0x80010010
    memory.s16(0x80010000)[0] = math.random(0, 3)
    for i = 0, 3 do memory.u32(0x80010010)[i] = math.random(0, 0x7fffffff) end
    return 'random words'
end
