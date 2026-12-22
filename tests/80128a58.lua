math.randomseed(272)
return function(case, gpr, memory)
    if case > 6 then return end
    gpr[7] = case % 2 == 0 and 0 or 0x80010000
    return case % 2 == 0 and 'without' or 'with the information'
end
