-- Begins with a state of 801471f4.
math.randomseed(561)
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[4], gpr[7] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
