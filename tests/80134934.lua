return function(case, gpr)
    if case > 120 then return end
    gpr[4] = case <= 60 and (case - 3) % 0x100000000 or 0x10000 + case - 60
    return case <= 60 and 'number' or 'number and more'
end
