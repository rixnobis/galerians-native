local values = { 0, 1, 2, 0x80123456, 0xffffffff }
return function(case, gpr)
    if not values[case] then return end
    gpr[4], gpr[5] = 0x80010000, values[case]
    return 'fixed list'
end
