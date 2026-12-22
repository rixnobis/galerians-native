math.randomseed(192)
return function(case, gpr, memory)
    if case > 3000 then return end
    local player, scene = 0x801c1778, 0x801af308
    local kind = math.random(0, 6)
    gpr[4], gpr[5] = kind, math.random(0, 4) == 0 and 1 or 0
    if math.random(0, 3) > 0 then
        memory.u32(0x801bf7c0)[0] = 0x80010100
        memory.s16(0x80010100 + 0x31ac)[0] = 0
    end
    local flags = memory.u32(scene + 0xae8)
    flags[0] = bit.band(flags[0], bit.bnot(0x400))
    memory.u16(scene + 0x68c)[0] = math.random(1, 3)
    memory.u16(0x8019321c)[0] = math.random(0, 3) == 0 and 1 or 0
    memory.s16(player)[0] = 0
    memory.s16(player + 0x1830)[0], memory.s16(player + 0x182e)[0] = math.random(0, 3) * (math.random(0, 1) == 0 and 200 or 77), math.random(0, 600)
    local heading = math.random(0, 4095)
    memory.u16(player + 0x1814)[0] = heading
    for i = 0, 2 do memory.s16(player + 0x17b0)[i] = math.random(0, 9) == 0 and math.random(-1, 0) or (case + i) % 3 + 1 end
    for n = 1, 3 do
        local actor = player + n * 6336
        local entry = player + 0x1790 + n * 8
        memory.u16(entry)[1] = (heading + math.random(-900, 900)) % 4096
        memory.u32(entry)[1] = math.random(0, 3000) ^ 2
        memory.s16(actor)[0], memory.s16(actor)[2] = n, 5
        memory.u16(actor + 0x185c)[0] = math.random(0, 7) == 0 and math.random(0, 56) or 1
        memory.s16(actor + 0x1824)[0] = 50
        memory.u16(actor + 0x72)[0] = math.random(0, 2) == 0 and math.random(14, 20) or 1
        memory.u32(actor + 0x7c)[0] = 0x80010000
        memory.u32(actor + 0x1858)[0] = math.random(0, 9) == 0 and 0x8000 or math.random(0, 9) == 0 and 0x10000000 or 0
        memory.u16(actor + 0x178a)[0], memory.u16(actor + 0x176c)[0] = 9, 9
    end
    return 'kind ' .. kind
end
