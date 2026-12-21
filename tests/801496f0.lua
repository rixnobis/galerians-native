return function(case, gpr)
    if case > 400 then return end
    gpr[4] = case <= 200 and (case - 150) % 0x100000000 or (0x80000000 - 100 + case - 200)
    return case <= 200 and 'small' or 'around the wrap'
end
