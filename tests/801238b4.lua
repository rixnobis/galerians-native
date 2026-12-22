-- Begins with a state of 801471f4.
math.randomseed(557)
return function(case, gpr, memory)
    if case > 60 then return end
    for i = 4, 6 do gpr[i] = math.random(0, 0xffff) end
    return 'any'
end
