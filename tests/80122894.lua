math.randomseed(408)
return function(case, gpr, memory)
    if case > 1500 then return end
    local player = 0x801c1778
    gpr[4] = player
    local walls = math.random(0, 3) == 0
    if not walls then
        memory.u32(0x801bf7c0)[0] = 0x80010100
        memory.s16(0x80010100 + 0x31ac)[0] = 0
    end
    local heading = math.random(0, 4095)
    memory.u16(player + 0x1814)[0], memory.s16(0x80191282)[0] = heading, math.random(-1, 3)
    for n = 1, 3 do
        local actor, entry = player + n * 6336, player + 0x1790 + n * 8
        memory.u16(entry)[1] = (heading + math.random(-900, 900)) % 4096
        memory.u32(entry)[1] = math.random(0, 4600) ^ 2
        memory.s16(actor)[2] = math.random(0, 5) == 0 and -1 or 5
        memory.u16(actor + 0x185c)[0] = math.random(0, 5) == 0 and 24 or 1
        memory.u32(actor + 0x1858)[0] = math.random(0, 4) == 0 and 2 ^ math.random(14, 28) or 0
    end
    return memory.s16(0x80191282)[0] < 0 and 'none chosen' or walls and 'walls' or 'no walls'
end
