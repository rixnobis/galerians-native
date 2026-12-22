-- Begins with a state of 801471f4.
math.randomseed(549)
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[4], gpr[5] = math.random(0, 640) + math.random(0, 1) * 0x10000, math.random(0, 256)
    return 'any place'
end
