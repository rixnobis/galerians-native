math.randomseed(716)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010100
    for i = 0, 9 do memory.s16(0x80010000)[i] = math.random(-0x8000, 0x7fff) end
    for i = 0, 2 do memory.s32(0x80010100)[i] = case % 4 == 0 and math.random(-0x7fffffff, 0x7fffffff) or math.random(-8192, 8192) end
    return 'any'
end
