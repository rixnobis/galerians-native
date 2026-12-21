local values = { 0, 1, 49, 50, 51, 99, 100, 101, 0x7fff, 0x8000, 0xffff }
return function(case, _, memory)
    if not values[case] then return end
    memory.u16(0x801af96c)[0] = values[case]
    return 'fixed list'
end
