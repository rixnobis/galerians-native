math.randomseed(801)
-- settlePad has a test of its own. Here it writes down what it is given: lui $t0, 0x8001; sw $a0, 256($t0); jr $ra; sw $a1, 260($t0).
return function(case, gpr, memory)
    if case > 60 then return end
    for i, word in ipairs { 0x3c088001, 0xad040100, 0x03e00008, 0xad050104 } do memory.u32(0x8018635c)[i - 1] = word end
    for _, data in ipairs { 0x801e2290, 0x801e22b4 } do
        for i = 0, 7 do memory.u8(data)[i] = math.random(0, 255) end
        memory.u8(data)[0], memory.u8(data)[1] = math.random(0, 3) == 0 and 255 or 0, ({ 0x41, 0x73, 0x12 })[math.random(1, 3)]
    end
    return 'any'
end
