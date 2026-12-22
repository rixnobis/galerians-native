return function(case, gpr, memory)
    if case > 8 then return end
    memory.u32(0x80193dfc)[0], memory.u32(0x80193e08)[0] = 0, case % 2
    memory.u32(0x80190e08)[0] = case % 4 == 1 and 1 or 0
    gpr[4] = case - 1
    return case % 4 == 1 and 'cut short before' or 'without the disc'
end, nil, { drive = true }
