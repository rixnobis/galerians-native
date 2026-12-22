math.randomseed(443)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = case <= 40 and math.random(0, 127 * 255) or math.random(0, 0x7fffffff) * (case % 2 == 0 and -1 or 1) % 0x100000000
    return case <= 40 and 'as loud as can be' or 'any number'
end
