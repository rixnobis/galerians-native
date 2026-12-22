math.randomseed(191)
return function(case, gpr, memory)
    if case > 1500 then return end
    local which = math.random(1, 3)
    local actor = 0x801c1778 + which * 6336
    gpr[4], gpr[5], gpr[6] = actor, math.random(0, 6), math.random(-1, 1) % 0x100000000
    memory.s16(actor)[0], memory.s16(actor)[1] = which, math.random(0, 30)
    memory.s16(actor + 4)[0] = math.random(0, 38)
    memory.u8(actor + 0x1758)[0] = math.random(0, 12)
    memory.s16(actor + 0x1824)[0], memory.s16(actor + 0x1826)[0] = math.random(0, 12), math.random(0, 1) * math.random(1, 9)
    memory.u16(actor + 0x1772)[0], memory.u16(actor + 0x1814)[0] = math.random(0, 4095), 1
    return 'any kind'
end
