math.randomseed(972)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 4, 7 do gpr[i] = math.random(1, 0x7fffffff) end
    return 'any'
end
