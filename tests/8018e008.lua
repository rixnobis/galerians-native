math.randomseed(901)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4] = case <= 2 and (case * 2 - 3) * 4096 or math.random(-4096, 4096)
    return 'any'
end
