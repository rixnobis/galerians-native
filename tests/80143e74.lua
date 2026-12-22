math.randomseed(178)
return function(case, gpr, memory)
    if case > 300 then return end
    local which = math.random(0, 3)
    local actor = 0x801c1778 + which * 6336
    gpr[4] = actor
    memory.s16(actor)[0], memory.s16(actor)[1] = which, math.random(0, 30)
    memory.u32(actor + 0x1870)[0] = math.random(0, 3) == 0 and 0x20 or 0
    memory.s16(actor + 0x72)[0] = math.random(4, 11)
    memory.u8(actor + 0x1758)[0] = ({ 0, 5, 1 })[math.random(1, 3)]
    memory.s16(0x801cad40)[0] = math.random(0, 1)
    return 'kind ' .. memory.u8(actor + 0x1758)[0]
end
