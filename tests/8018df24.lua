math.randomseed(956)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 200 then return end
    local far = ({ 5, 5000, 0x7fffffff })[case % 3 + 1]
    gpr[4], gpr[5] = math.random(-far, far), math.random(-far, far)
    if case % 10 == 0 then gpr[4], gpr[5] = 0x80000, -1 end
    return 'any'
end
