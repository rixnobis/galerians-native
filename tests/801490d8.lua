math.randomseed(360)
return function(case, gpr, memory)
    if case > 1500 then return end
    local player = 0x801c1778
    local actor = player + 6336 * math.random(1, 3)
    gpr[4], gpr[5], gpr[6] = actor, math.random(0, 12), math.random(0, 600)
    gpr[7] = math.random(0, 1) * 0x80010000
    memory.u16(actor + 0x1814)[0] = math.random(0, 4095)
    memory.u16(actor + 0x1792)[0] = (memory.u16(actor + 0x1814)[0] + math.random(-1200, 1200)) % 4096
    memory.u32(actor + 0x1794)[0] = math.random(0, 3000) ^ 2
    memory.u16(player + 0x185c)[0] = math.random(0, 3) == 0 and math.random(0, 56) or 1
    memory.u32(player + 0x1858)[0] = math.random(0, 9) == 0 and 0x8000 or 0
    if math.random(0, 1) == 0 then
        memory.u32(0x801bf7c0)[0] = 0x80010100
        memory.s16(0x80010100 + 0x31ac)[0] = 0
    end
    return 'any'
end
