math.randomseed(261)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[6], gpr[7] = math.random(0, 4095), math.random(10, 300)
    return 'any'
end
