return function(case, gpr)
    if case > 50 then return end
    gpr[4] = (case - 5) % 0x100000000
    return 'every kind'
end
