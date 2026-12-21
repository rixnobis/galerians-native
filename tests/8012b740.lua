local values = { 0, 1, 2, 7, 0xffffffff, 0x12345678 }
return function(case, gpr, memory)
    if not values[case] then return end
    gpr[4] = values[case]
    memory.u32(0x801917a0)[0] = 0xdeadbeef
    return 'fixed list'
end
