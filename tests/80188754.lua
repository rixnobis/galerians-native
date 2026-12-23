math.randomseed(712)
return function(case, gpr, memory)
    if case > 30 then return end
    for i = 4, 6 do gpr[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
