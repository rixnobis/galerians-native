math.randomseed(536)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[5], gpr[6] = math.random(0, 1), math.random(0, 3)
    return gpr[5] == 0 and 'off' or 'on'
end
