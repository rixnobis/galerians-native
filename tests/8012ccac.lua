math.randomseed(91)
return function(case, gpr, memory)
    if case > 1000 then return end
    local index, count = math.random(-1, 14), math.random(-1, 20)
    local used = case % 4 == 0 and 200 - count + math.random(-2, 1) or math.random(0, 170)
    if used < 0 then used = 0 end
    gpr[4], gpr[5] = 0x80010000, 0x80010100
    gpr[6], gpr[7] = index % 0x10000 + 0x20000, count % 0x10000 + 0x20000
    for i = 0, 0x4ff do memory.u16(0x80010100)[i] = math.random(0, 0xffff) end
    memory.u32(0x80010900)[0] = math.random(0, 200)
    memory.u16(0x801bc158)[0], memory.u16(0x801bc158)[1] = math.random(5, 12), used
    memory.u32(0x80191800)[0] = 0x80014000
    if index < 0 then return 'negative index' end
    return used + count >= 200 and 'no room' or index >= 13 and 'index too large' or 'added'
end
