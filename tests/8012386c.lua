return function(case, gpr)
    if case > 20 then return end
    gpr[4] = case * 1234567 % 0x100000000
    return 'any'
end
