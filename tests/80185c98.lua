math.randomseed(875)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 60 then return end
    for i = 4, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    gpr[4] = math.random(0, 3) + math.random(0, 1) * 256
    return 'any'
end
