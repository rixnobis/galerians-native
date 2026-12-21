local values = { 0, 1, 0xffffffff, 0x10000, 0x8000, 0x7fff, 0x12345 }
return function(case, gpr, memory)
    if not values[case] then return end
    gpr[4] = values[case]
    memory.s16(0x801adc82)[0] = -77
    return 'fixed list'
end
