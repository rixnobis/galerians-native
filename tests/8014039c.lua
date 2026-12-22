math.randomseed(137)
return function(case, gpr, memory)
    if case > 4000 then return end
    local actor, rare = 0x801c1778, function() return math.random(0, 9) == 0 end
    gpr[4] = actor
    memory.u32(actor + 0x7c)[0] = 0x80010000
    memory.u16(0x80010062)[0] = rare() and 0x80 or 0x7f
    local flags = memory.u32(0x801af308 + 0xae8)
    flags[0] = rare() and bit.bor(flags[0], 0x400) or bit.band(flags[0], bit.bnot(0x400))
    memory.u16(actor + 0x185c)[0] = math.random(0, 1) == 0 and math.random(0, 56) or math.random(10, 15)
    memory.s16(actor + 0x1824)[0] = rare() and math.random(-1, 0) or 50
    memory.u16(actor + 0x72)[0] = math.random(0, 1) == 0 and math.random(12, 27) or 1
    memory.u8(actor + 0x1758)[0] = math.random(2, 3)
    memory.s16(actor + 4)[0] = math.random(0, 2)
    memory.u32(0x801912c4)[0] = rare() and 1 or 0
    return 'reasons at random'
end
