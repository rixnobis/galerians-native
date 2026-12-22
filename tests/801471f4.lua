math.randomseed(362)
return function(case, _, memory)
    if case > 60 then return end
    local player = 0x801c1778
    memory.u16(player + 0x1814)[0] = math.random(0, 4095)
    memory.u16(player + 0x182e)[0] = math.random(0, 3) * 100
    memory.u32(player + 0x1858)[0] = bit.bxor(memory.u32(player + 0x1858)[0], math.random(0, 3) == 0 and 0x40000000 or 0)
    memory.u16(0x801af308 + 0xaa0 + 0x40)[0] = math.random(0, 31)
    memory.u16(0x801af970)[0] = math.random(0, 1)
    memory.u16(0x801acc42)[0] = math.random(0, 1) * 255
    memory.u16(0x801ac8d8)[0] = math.random(0, 0xffff)
    return 'any'
end
