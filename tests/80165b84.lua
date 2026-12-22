return function(case, gpr, memory)
    if case > 5 then return end
    gpr[4] = case * 0x10203040 % 0x100000000
    for i = 0, 3 do memory.u16(0x80193dec)[i] = 0x55aa + i end
    return 'any'
end
