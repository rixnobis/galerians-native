math.randomseed(245)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4], gpr[5], gpr[7] = math.random(0, 0x7fff) + math.random(0, 1) * 0x30000, math.random(0, 3) * 16, 16
    return 'any'
end
