math.randomseed(107)
return function(case, gpr, memory)
    if case > 500 then return end
    local stage = math.random(-1, 7)
    gpr[5] = 0x80010000
    memory.s16(0x80010000)[0] = stage
    memory.s16(0x801c00a4)[0], memory.s16(0x801c00a4)[1] = math.random(-20, 300), math.random(-20, 80)
    memory.s16(0x801c00a8)[0] = math.random(0, 6)
    for i = 0, 5 do memory.s16(0x801c00b0)[i] = math.random(-300, 300) end
    for i = 0, 29 do memory.s16(0x801929e0)[i] = math.random(-300, 300) end
    for i = 0, 47 do memory.u8(0x801c0070)[i] = math.random(0, 255) end
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    return 'stage ' .. stage
end
