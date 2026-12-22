local values = { 0, 1, 2, 0xffffffff, 0x10000, 0x80019000 }
return function(case, _, memory)
    if not values[case] then return end
    memory.u32(0x801acbb8)[0] = values[case]
    return 'fixed list'
end
