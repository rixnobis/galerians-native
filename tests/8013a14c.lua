math.randomseed(156)
return function(case, gpr)
    if case > 200 then return end
    gpr[4] = case <= 20 and case - 1 or math.random(0, 0x7fffffff) * 2 + case % 2
    return case % 2 == 1 and 'even or small' or 'odd or small'
end
