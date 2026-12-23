math.randomseed(882)
-- Begins with a state of 80185a3c.
-- The three library functions write down what they are given.
return function(case, gpr, memory)
    if case > 20 then return end
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040100 } do memory.u32(0x8017954c)[i - 1] = word end
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040104 } do memory.u32(0x80179380)[i - 1] = word end
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040108 } do memory.u32(0x80179310)[i - 1] = word end
    memory.u32(0x801eb578)[0] = 0x80010400
    memory.u32(0x80010400)[28] = math.random(0, 0x7fffffff)
    return 'any'
end
