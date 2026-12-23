math.randomseed(900)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 200 then return end
    local far = case % 2 == 0 and 0x7fffffff or 40000
    gpr[4], gpr[5] = math.random(-far, far), math.random(-far, far)
    return 'any'
end
