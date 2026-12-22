math.randomseed(108)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4], gpr[6], gpr[7] = 0x80010000, 0x80010010, 0x80010012
    local volume = math.random(0, 127)
    gpr[5] = volume + math.random(0, 9) * 0x10000
    local spread = case <= 1000 and 1500 or 8000
    local x, z = math.random(-2000, 2000), math.random(-2000, 2000)
    memory.s32(0x801c1778 + 0x17c8)[0] = x * 4096 + math.random(0, 4095)
    memory.s32(0x801c1778 + 0x17d0)[0] = z * 4096 + math.random(0, 4095)
    memory.s16(0x80010000)[0], memory.s16(0x80010000)[1] = x + math.random(-spread, spread), z + math.random(-spread, spread)
    memory.u16(0x801c1778 + 0x1814)[0] = math.random(0, 0xffff)
    memory.u32(0x801bf7c4)[0] = math.random(1000, 8000)
    return spread == 1500 and 'near' or 'far'
end
