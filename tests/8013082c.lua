return function(case, gpr)
    if case > 12 then return end
    gpr[5] = (case - 1) % 6 + case * 0x10000
    return 'notes 0 to 5'
end
