math.randomseed(57)
return function(case, gpr, memory)
    if case > 500 then return end
    local index, old = math.random(0, 7), math.random(0, 7)
    if case > 450 then index = 0xffff end
    gpr[4], gpr[5] = 0x80010000, index
    for i = 0, 9 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    memory.s16(0x80010006)[0] = case > 450 and -1 or old
    memory.u32(0x80010010)[0], memory.u32(0x80010014)[0] = 0x80010100, 0x80010abc
    memory.u32(0x8001010c)[0], memory.u32(0x80010110)[0] = 0x80010220, 0x80010400
    for i = -12, 95 do memory.u16(0x80010220)[i] = math.random(0, 0xffff) end
    for i = 0, 7 do memory.u16(0x80010226)[i * 12] = math.random(0, 2) end
    return case > 450 and 'over 16 bits' or index == old and 'same' or 'other'
end
