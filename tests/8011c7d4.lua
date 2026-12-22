-- Begins with a state of 801471f4.
math.randomseed(550)
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 0, 5 do memory.u16(0x801acc40)[i] = math.random(1, 0xffff) end
    return 'any'
end
