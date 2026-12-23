math.randomseed(957)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 4, 7 do gpr[i] = math.random(1, 0x7fffffff) end
    gpr[4] = 0x80010000
    return 'any'
end
