math.randomseed(173)
return function(case, gpr, memory)
    if case > 1000 then return end
    local actor = 0x801c1778
    gpr[4], gpr[5] = actor, math.random(0, 3)
    memory.u16(actor + 0x185c)[0] = math.random(0, 7) == 0 and 24 or 1
    memory.u16(actor + 0x176e)[0] = math.random(0, 3)
    memory.u32(actor + 0x1750)[0] = 0x80010000
    memory.u8(0x80010006)[0] = math.random(0, 255)
    memory.u8(actor + 0x1758)[0], memory.s16(actor + 0x175a)[0] = math.random(0, 27), math.random(0, 600)
    return 'hits'
end
