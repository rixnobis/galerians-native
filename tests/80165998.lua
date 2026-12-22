-- Begins with a state of 801471f4.
math.randomseed(642)
return function(case, _, memory)
    if case > 20 then return end
    for i = 0, 3 do memory.u16(0x80193dec)[i] = math.random(1, 0xffff) end
    for i = 0, 7 do memory.u8(0x801ccb34)[i] = math.random(2, 255) end
    return 'any'
end
