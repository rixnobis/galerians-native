math.randomseed(703)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = math.random(0, 0x7fffffff)
    return 'any'
end
