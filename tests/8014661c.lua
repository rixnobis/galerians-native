-- Begins with a state of 801471f4.
math.randomseed(619)
return function(case, gpr, memory)
    if case > 200 then return end
    local which = math.random(0, 9)
    gpr[4] = which + math.random(0, 9) * 0x10000
    for i = 5, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
