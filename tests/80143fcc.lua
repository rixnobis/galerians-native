math.randomseed(174)
return function(case, gpr, memory)
    if case > 600 then return end
    local which = math.random(0, 3)
    local actor = 0x801c1778 + which * 6336
    gpr[4], gpr[5] = actor, math.random(-1, 6) % 0x100000000
    memory.s16(actor)[0], memory.s16(actor)[1] = which, math.random(0, 30)
    memory.s16(actor + 4)[0] = ({ 0, 36, 5 })[math.random(1, 3)]
    memory.s16(actor + 0x1824)[0], memory.s16(actor + 0x1826)[0] = math.random(0, 12), math.random(0, 1) * math.random(1, 9)
    memory.u32(0x801af308 + 0x688)[0], memory.u16(0x801af308 + 0x68c)[0] = math.random(0, 3), math.random(1, 3)
    return 'kind ' .. memory.s16(actor + 4)[0]
end
