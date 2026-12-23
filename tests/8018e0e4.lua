math.randomseed(902)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 4 then return end
    -- CdInit works at the second try: lui $t0, 0x8001; lw $v0, 0($t0); addiu $t1, $zero, 1; jr $ra; sw $t1, 0($t0)
    for i, word in ipairs { 0x3c088001, 0x8d020000, 0x24090001, 0x03e00008, 0xad090000 } do memory.u32(0x80176100)[i - 1] = word end
    memory.u32(0x80010000)[0] = case % 2
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040100 } do memory.u32(0x80173108)[i - 1] = word end
    -- CdControl: lui $t0, 0x8001; lbu $t1, 0($a1); sw $a0, 260($t0); sw $a2, 264($t0); jr $ra; sw $t1, 268($t0)
    for i, word in ipairs { 0x3c088001, 0x90a90000, 0xad040104, 0xad060108, 0x03e00008, 0xad09010c } do memory.u32(0x8017345c)[i - 1] = word end
    return 'any'
end
