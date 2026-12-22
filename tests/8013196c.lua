-- Begins with a state of 801471f4.
math.randomseed(590)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 5) + math.random(0, 9) * 0x10000
    for i = 0, 5 do memory.s16(0x80010000 + i * 28)[10] = math.random(0, 1) == 0 and math.random(-2, 2) or math.random(-0x8000, 0x7fff) end
    return 'any'
end
