math.randomseed(56)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010080
    memory.u32(0x80010080)[0] = math.random(0, 0xff) * 0x1000000 + math.random(0, 0x7ffff) * 4
    for i = 0, 27 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    local count = math.random(0, 19) == 0 and math.random(-1, 0) or math.random(1, 8)
    memory.u32(0x80010000)[0] = case % 20 == 0 and 0 or 0x10000
    memory.s16(0x80010004)[0] = count
    memory.u32(0x80010014)[0], memory.u32(0x80010018)[0] = 0x80010100, 0x80010400
    memory.u32(0x801aff5c)[0] = 0x80012200
    local pages = { 0, 0x1f, 0x7f, 0xffff }
    for i = 0, 7 do
        local part = memory.u16(0x80010100 + i * 24)
        for j = 0, 11 do part[j] = math.random(0, 0xffff) end
        part[0] = math.random(0, 63) * 2
        part[9] = pages[math.random(1, 4)]
    end
    for i = 0, 99 do memory.u16(0x80010400)[i] = math.random(0, 0xffff) end
    return case % 20 == 0 and 'not shown' or count < 0 and 'negative' or count == 0 and 'empty' or 'drawn'
end
