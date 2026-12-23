math.randomseed(790)
-- What the library says came from the drive, and what the last command was, are made up: its two functions for that are others here. The first gives an answer as well.
return function(case, gpr, memory)
    if case > 400 then return end
    -- lui $t0, 0x8001; lw $v0, 0($t0); lw $t1, 8($t0); lw $t2, 12($t0); sw $t1, 0($a1); jr $ra; sw $t2, 4($a1)
    for i, word in ipairs { 0x3c088001, 0x8d020000, 0x8d090008, 0x8d0a000c, 0xaca90000, 0x03e00008, 0xacaa0004 } do memory.u32(0x80173184)[i - 1] = word end
    -- lui $t0, 0x8001; lw $v0, 4($t0); jr $ra; nop
    for i, word in ipairs { 0x3c088001, 0x8d020004, 0x03e00008, 0 } do memory.u32(0x80173060)[i - 1] = word end
    -- What is called next writes down what it is given: lui $t0, 0x8001; sw $a0, 256($t0); lw $t1, 0($a1); nop; jr $ra; sw $t1, 260($t0). When the lid is open there is no second argument.
    for i, word in ipairs { 0x3c088001, 0xad040100, 0x8ca90000, 0, 0x03e00008, 0xad090104 } do memory.u32(0x80010200)[i - 1] = word end
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040108 } do memory.u32(0x80010240)[i - 1] = word end
    local sent, last = ({ 0, 1, 14, 15, 15, 16, 17, 6 })[math.random(1, 8)], math.random(0, 3) == 0 and math.random(1, 17)
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = ({ 0, 1, 2, 2, 5, 5 })[math.random(1, 6)], last or sent
    for i = 8, 15 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    memory.u32(0x801acb9c)[0], memory.u32(0x801acb34)[0], memory.u32(0x801acb98)[0] = sent, 0x80010200, math.random(0, 255)
    memory.u32(tonumber(memory.u32(0x801acb88)[0]))[3] = math.random(0, 2) > 0 and 0x80010240 or 0
    memory.u32(0x801acb88)[0] = 0x801eb6e8 + math.random(0, 1) * 112
    memory.u32(tonumber(memory.u32(0x801acb88)[0]))[3] = math.random(0, 2) > 0 and 0x80010240 or 0
    return 'sent ' .. sent
end
