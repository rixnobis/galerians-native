math.randomseed(762)
return function(case, gpr, memory)
    if case > 150 then return end
    gpr[4], gpr[5] = 0x80010000, case % 2 == 0 and 0x80010000 or 0x80010100
    for i = 0, 9 do memory.s16(0x80010000)[i] = math.random(-0x8000, 0x7fff) end
    return 'any'
end
