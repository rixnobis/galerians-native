math.randomseed(122)
return function(case, _, memory)
    if case > 300 then return end
    local flags = memory.u32(0x801af308 + 0xae8)
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x80)), math.random(0, 7) == 0 and 0x80 or 0)
    for i = 1, 3 do memory.s16(0x801c1778 + i * 6336 + 4)[0] = math.random(-1, 1) end
    memory.u16(0x801c1778 + 0x185c)[0] = math.random(0, 3) == 0 and math.random(0, 30) or math.random(0, 1) * 24
    memory.u16(0x801c1778 + 0x72)[0] = math.random(69, 75)
    memory.u32(0x801c1778 + 0x1858)[0] = math.random(0, 3)
    return 'state and animation'
end
