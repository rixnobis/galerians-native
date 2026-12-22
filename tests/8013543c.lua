-- Begins with a state of 801471f4.
math.randomseed(594)
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 6 do memory.u32(0x801c00f0)[i] = math.random(0, 0x7fffffff) end
    for i = 0, 11 do memory.u32(0x801c1468)[i] = math.random(0, 0x7fffffff) end
    return 'any'
end
