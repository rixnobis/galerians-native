return function(case, gpr)
    if case > 12 then return end
    gpr[5] = (case - 3) % 0x100000000
    return 'numbers'
end
