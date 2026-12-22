math.randomseed(78)
return function(case, gpr, memory)
    if case > 1000 then return end
    local range, steps = case <= 800 and 5000 or 0x3fffffff, math.random(1, 30)
    if case % 5 == 0 then steps = -steps end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010010, 0x80010020, steps % 0x100000000
    for i = 0, 7 do memory.s32(0x80010000)[i] = math.random(-range, range) end
    for i = 0, 3 do memory.u16(0x80010020)[i] = math.random(0, 0xffff) end
    return range == 5000 and 'near' or 'far'
end
