math.randomseed(132)
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4] = 0x801c1778
    memory.s16(0x801c1778 + 0x1824)[0] = math.random(-1, 5)
    memory.u32(0x801c1778 + 0x1858)[0] = math.random(0, 1) == 0 and 0 or bit.lshift(1, math.random(0, 30))
    memory.u16(0x801c1778 + 0x185c)[0] = math.random(22, 25)
    return 'around the limits'
end
