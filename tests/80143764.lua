return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80010004)[0] = case <= 150 and 6 or 5
    memory.u16(0x80010072)[0] = case % 150 == 0 and 0xffff or case % 150
    return case <= 150 and 'kind 6' or 'another kind'
end
