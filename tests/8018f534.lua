math.randomseed(728)
return function(case, gpr, memory)
    if case > 60 then return end
    -- setStreamVolume only sets registers of the drive, which aren't compared. Here it writes its argument down: lui $t0, 0x8001; jr $ra; sw $a0, 0($t0).
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040000 } do memory.u32(0x80165764)[i - 1] = word end
    memory.u32(0x801eb6c8)[0] = case % 3
    memory.s32(0x801acb70)[0], memory.s32(0x801acb74)[0] = math.random(-0x7fff, 0x7fff), math.random(-0x7fff, 0x7fff)
    gpr[4] = math.random(0, 0x7fff)
    return 'any'
end
