return function(case, gpr)
    if case > 20 then return end
    gpr[4] = case > 12 and 2 ^ (case + 10) or (case - 6) % 0x100000000
    return 'number'
end
