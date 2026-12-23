math.randomseed(905)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4], gpr[5] = math.random(-400, 400), math.random(-400, 400)
    return 'any'
end
