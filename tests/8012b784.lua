local values = { 0, 4, 20, 40, 5000, 0xfffffffc }
return function(case, gpr, memory)
    if not values[case] then return end
    gpr[4] = values[case]
    memory.u32(0x801917a0)[0] = case == 1 and 0xffffffff or 7
    return 'fixed list'
end
