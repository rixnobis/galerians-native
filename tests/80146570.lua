math.randomseed(252)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4] = math.random(0, 9) + math.random(0, 1) * 0x10000
    for i = 5, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
