math.randomseed(109)
return function(case, gpr, memory)
    if case > 2000 then return end
    local scene = 0x801af308
    local hidden = math.random(0, 19) == 0
    gpr[4] = (math.random(0, 9) == 0 and math.random(-20, 5) or math.random(0, 700)) % 0x100000000
    gpr[5], gpr[6], gpr[7] = hidden and 1 or 0, math.random(0, 1), math.random(0, 1)
    for i = 0, 3059 do memory.u8(0x801cb4c0)[i] = math.random(0, 255) end
    for i = 0, 79 do memory.u8(0x80193928)[i] = math.random(0, 255) end
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.u16(0x8019394c)[0] = math.random(0, 1) == 0 and math.random(0, 29) or math.random(0, 1) * 15 + 14
    memory.u16(0x80193920)[0], memory.u16(0x801af970)[0] = math.random(0, 1), math.random(0, 3)
    memory.s16(0x801c1778 + 0x1824)[0] = math.random(0, 150)
    memory.u16(scene + 0x664)[0] = math.random(0, 1) == 0 and 100 or math.random(0, 99)
    memory.u16(scene + 0x668)[0] = math.random(0, 1)
    memory.s16(scene + 0x66a)[0] = math.random(-1, 200)
    memory.s32(scene + 0x66c)[0] = math.random(0, 3)
    for i = 0, 3 do memory.s32(scene + 0x670)[i] = math.random(-1, 200) end
    memory.u16(scene + 0x68c)[0] = math.random(1, 3)
    return hidden and 'hidden' or 'shown'
end
