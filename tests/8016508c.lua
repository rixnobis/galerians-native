math.randomseed(282)
return function(case, gpr)
    if case > 200 then return end
    for i = 4, 7 do gpr[i] = math.random(-30000, 30000) % 0x100000000 end
    return 'any'
end
