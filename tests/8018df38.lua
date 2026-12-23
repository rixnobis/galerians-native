math.randomseed(717)
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4] = case <= 10 and ({ 0, 1, -1, 4095, -4095, 4094, 2048, -2048, 4, 6 })[case] or math.random(-4095, 4095)
    return 'any'
end
