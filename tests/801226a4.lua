math.randomseed(202)
return function(case, gpr, memory)
    if case > 3000 then return end
    local player = 0x801c1778
    gpr[4] = player
    local walls = math.random(0, 3) == 0
    if not walls then
        memory.u32(0x801bf7c0)[0] = 0x80010100
        memory.s16(0x80010100 + 0x31ac)[0] = 0
    end
    memory.u16(0x801af974)[0] = math.random(0, 2)
    memory.u16(0x8019321c)[0] = math.random(0, 3) == 0 and 1 or 0
    memory.s16(player)[0] = 0
    local heading, spread = math.random(0, 4095), math.random(0, 2) == 0 and 900 or 2047
    memory.u16(player + 0x1814)[0], memory.u16(player + 0x1812)[0] = heading, 0x5555
    for i = 0, 2 do memory.s16(player + 0x17b0)[i] = math.random(0, 9) == 0 and math.random(-1, 0) or (case + i) % 3 + 1 end
    for n = 1, 3 do
        local actor, entry = player + n * 6336, player + 0x1790 + n * 8
        memory.u16(entry)[1] = (heading + math.random(-spread, spread)) % 4096
        memory.u32(entry)[1] = math.random(0, 4600) ^ 2
        memory.s16(actor)[0], memory.s16(actor)[2] = n, 5
        memory.u16(actor + 0x185c)[0] = math.random(0, 5) == 0 and 24 or math.random(0, 5) == 0 and math.random(0, 56) or 1
        memory.s16(actor + 0x1824)[0] = math.random(0, 3) == 0 and 0 or 50
        memory.u16(actor + 0x72)[0] = 1
        memory.u32(actor + 0x7c)[0] = 0x80010000
        memory.u32(actor + 0x1858)[0] = math.random(0, 4) == 0 and 2 ^ math.random(14, 28) or 0
    end
    return walls and 'walls' or 'no walls'
end
