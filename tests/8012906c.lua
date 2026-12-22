math.randomseed(95)
return function(case, gpr, memory)
    if case > 1000 then return end
    local player, scene = 0x801c1778, 0x80010000
    gpr[4], gpr[7] = scene, math.random(0, 0xffff)
    local frames = case <= 500 and 0 or math.random(1, 17)
    if case > 850 then frames = 2 end
    memory.s16(0x80191340)[0], memory.s16(0x80191340)[1] = frames, math.random(0, 1)
    memory.s16(player + 4)[0] = math.random(0, 3) == 0 and 1 or 0
    memory.u16(player + 0x185c)[0] = 0
    memory.u16(player + 0x176e)[0] = math.random(0, 7) == 0 and 1 or 0
    memory.u16(player + 0x1770)[0] = math.random(0, 7) == 0 and 1 or 0
    memory.u32(player + 0x1858)[0] = math.random(0, 0x3fff)
    memory.u32(scene + 0x3c)[0] = 0
    memory.u32(scene + 0xae8)[0] = math.random(0, 0xffff)
    memory.u32(0x801e2288)[0] = 0
    memory.s16(0x801acc42)[0] = 255
    memory.u16(0x801ac8dc)[0] = math.random(0, 0xffff)
    memory.s16(0x801afdf4)[0] = math.random(0, 5)
    memory.u16(0x801acb64)[0] = math.random(0, 9) == 0 and 0xffff or math.random(0, 0xffff)
    memory.u16(0x801adc88)[0], memory.u16(0x801afeaa)[0] = math.random(0, 3), math.random(0, 5)
    return frames == 0 and 'nothing asked for' or frames == 2 and 'second frame' or 'another frame'
end
