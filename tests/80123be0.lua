math.randomseed(49)
return function(case, gpr, memory)
    if case > 3000 then return end
    gpr[4], gpr[5], gpr[6] = 0x80010000, math.random(-3, 3) % 0x100000000, math.random(-3, 3) % 0x100000000
    memory.u8(0x80010000)[0x11] = math.random(0, 4)
    memory.u8(0x80010000)[0x12] = math.random(0, 255)
    memory.u32(0x8001001c)[0] = 0x80010100
    local count = math.random(0, 5)
    for i = 0, count do
        local head, points = memory.s16(0x80010100 + i * 36), memory.s32(0x80010104 + i * 36)
        head[0] = i == count and math.random(-3, -1) or math.random(0, 3)
        head[1] = math.random(0, 9) == 0 and ({ -1, 255, 256, 258 })[math.random(1, 4)] or math.random(0, 4)
        for j = 0, 7 do points[j] = math.random(-5, 5) end
    end
    local off = case > 2800
    memory.s16(0x801af1f0)[0] = off and case % 2 or math.random(0, 1) * 2
    memory.s16(0x801adc8a)[0] = off and 1 - case % 2 or 0
    memory.s16(0x801912a0)[0] = math.random(-0x8000, 0x7fff)
    return off and 'search off' or count .. ' zones'
end
