math.randomseed(896)
-- Begins with a state of 8018c1d4.
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 4, 7 do gpr[i] = math.random(0, case % 3 == 0 and 0x7fffffff or 8000) end
    return 'any'
end
