local values = { 0, 1, 2, 163, 164, 327, 328, 1000, 0x7fff, 0x8000, 0xffff }
return function(case, _, memory)
    if not values[case] then return end
    memory.u16(0x801af994)[0] = values[case]
    return 'fixed list'
end
