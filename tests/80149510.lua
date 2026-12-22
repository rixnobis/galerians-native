-- Begins with a state of 801471f4.
math.randomseed(700)
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 4, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    gpr[4] = 0x801c1778
    memory.u32(0x801c1778 + 0xa14)[0], memory.u32(0x801c1778 + 0x1824)[0], memory.u32(0x801c1778 + 0x1780)[0] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
