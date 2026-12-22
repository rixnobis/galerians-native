-- Begins with a state of 801471f4.
math.randomseed(560)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 17 do memory.s16(0x801ae184)[i * 2], memory.s16(0x801ae184)[i * 2 + 1] = math.random(0, 9) == 0 and 320 or math.random(-10, 700), math.random(0, 240) end
    return 'anywhere'
end
