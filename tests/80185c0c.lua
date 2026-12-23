math.randomseed(921)
-- Begins with a state of 80185a3c.
-- The two library functions only write down what they are given.
return function(case, gpr, memory)
    if case > 6 then return end
    for i = 0, 19 do memory.u32(0x801e2290)[i] = math.random(1, 0x7fffffff) end
    for i = 0, 1 do memory.u16(0x801ac900 + i * 64)[7], memory.u16(0x801ac900 + i * 64)[8] = 0, 0 end
    for i, word in ipairs { 0x3c088001, 0xad040100, 0x03e00008, 0xad050104 } do memory.u32(0x801866fc)[i - 1] = word end
    memory.u32(0x80182790)[0], memory.u32(0x80182790)[1] = 0x03e00008, 0
    return 'any'
end
