math.randomseed(741)
-- What the library says came from the drive, and what the last command was, are made up: its two functions for that are others here. The first gives an answer as well.
return function(case, gpr, memory)
    if case > 80 then return end
    -- lui $t0, 0x8001; lw $v0, 0($t0); lw $t1, 8($t0); lw $t2, 12($t0); sw $t1, 0($a1); jr $ra; sw $t2, 4($a1)
    for i, word in ipairs { 0x3c088001, 0x8d020000, 0x8d090008, 0x8d0a000c, 0xaca90000, 0x03e00008, 0xacaa0004 } do memory.u32(0x80173184)[i - 1] = word end
    -- lui $t0, 0x8001; lw $v0, 4($t0); jr $ra; nop
    for i, word in ipairs { 0x3c088001, 0x8d020004, 0x03e00008, 0 } do memory.u32(0x80173060)[i - 1] = word end
    memory.u32(0x801acb2c)[0] = case % 8 > 0 and 1 or 0
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = ({ 2, 2, 2, 5, 0 })[math.random(1, 5)], math.random(0, 2) > 0 and 17 or 16
    -- Two digits in each byte: the minute, the second and the sector.
    for i = 8, 15 do memory.u8(0x80010000)[i] = math.random(0, 5) * 16 + math.random(0, 9) end
    return case % 8 > 0 and 'asked' or 'not asked'
end, nil, { drive = true }
