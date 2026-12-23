math.randomseed(890)
-- Begins with a state of 8018c1d4.
return function(case, gpr, memory)
    if case > 150 then return end
    for i = 0, 3 do for k = 0, 2 do memory.s32(0x80010000 + i * 16)[k] = math.random(-5000, 5000) end end
    if case % 3 == 0 then for i = 0, 15 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010010, math.random(0, 4096), 0x80010100
    return 'any'
end
