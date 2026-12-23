math.randomseed(955)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = math.random(-1, 1) * math.random(0, 2 ^ (case % 31))
    return 'any'
end
