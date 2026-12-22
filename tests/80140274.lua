-- Begins with a state of 801471f4.
math.randomseed(609)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], memory.s16(0x80010000 + 0x175a)[0] = 0x80010000, case % 2 == 0 and math.random(-9, 9) * 200 or math.random(-0x8000, 0x7fff)
    return 'any'
end
