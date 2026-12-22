-- Begins with a state of 801471f4.
math.randomseed(573)
return function(case, gpr, memory)
    if case > 300 then return end
    memory.s16(0x80191444)[0], memory.u32(0x801acb64)[0] = math.random(-1, 15), math.random(0, 0x7fffffff)
    return 'any'
end
