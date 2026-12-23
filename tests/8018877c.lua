math.randomseed(781)
return function(case, gpr, memory)
    if case > 30 then return end
    for i = 4, 6 do gpr[i] = math.random(-300, 300) end
    return 'any'
end
