-- Begins with a state of 801471f4.
math.randomseed(613)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], memory.s16(0x80011824)[0], memory.s16(0x80011826)[0] = 0x80010000, math.random(-3, 6), math.random(-1, 5)
    return memory.s16(0x80011826)[0] == 0 and 'no limit' or 'limit'
end
