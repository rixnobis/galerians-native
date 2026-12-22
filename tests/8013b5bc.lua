return function(case, gpr, memory)
    if case > 8 then return end
    gpr[4], gpr[5] = 0x801c1778 + case % 4 * 6336, 0x80120000 + case * 4
    memory.s16(gpr[4])[0] = case % 4
    return 'the four'
end
