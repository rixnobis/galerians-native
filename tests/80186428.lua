math.randomseed(705)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4], gpr[5] = case % 2, math.random(1, 255)
    return 'any'
end
