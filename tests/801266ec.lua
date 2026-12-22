-- Begins with a state of 801471f4.
math.randomseed(700)
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 4, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    memory.u16(0x801af2b0)[0] = math.random(1, 0xffff)
    return 'any'
end
