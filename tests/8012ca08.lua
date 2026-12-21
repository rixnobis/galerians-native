math.randomseed(27)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4] = 0x80010000
    for i = 0, 63 do memory.u32(0x80010000)[i] = math.random(0, 0xffff) end
    memory.s16(0x80010000)[0] = math.random(-1, 11)
    memory.s16(0x801bc158)[0] = math.random(0, 12)
    for i = 0, 77 do memory.u32(0x801bc7a0)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    for i = 0, 12 do memory.s16(0x801bc7a0 + i * 24)[0] = math.random(-1, 20) end
    gpr[5] = math.random(-1, 20) % 0x100000000
    -- 10000h is zero in the half that counts.
    gpr[6] = ({ 0, 1, 0x10000, 0xffffffff })[math.random(1, 4)]
    return gpr[6] % 0x10000 == 0 and 'own' or 'shared'
end
