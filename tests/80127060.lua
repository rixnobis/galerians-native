local values = { 0, 1, 10799998, 10799999, 10800000, 10800001, 0x7fffffff, 0x80000000, 0xffffffff }
return function(case, _, memory)
    if not values[case] then return end
    memory.u32(0x801afdec)[0] = values[case]
    return 'fixed list'
end
