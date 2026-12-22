return function(case, gpr)
    if case > 120 then return end
    gpr[4] = (case - 10) % 0x100000000
    return 'every number'
end
