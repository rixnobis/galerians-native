math.randomseed(891)
-- Begins with a state of 8018c1d4.
return function(case, gpr, memory)
    if case > 150 then return end
    for i = 0, 3 do for k = 0, 2 do memory.s32(0x80010000 + i * 16)[k] = math.random(-5000, 5000) end end
    if case % 3 == 0 then for i = 0, 15 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end end
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010010, 0x80010020, math.random(0, 4096)
    for i = 4, 6 do memory.u32(tonumber(gpr[29]))[i] = 0x800100f0 + i * 16 end
    return 'any'
end
