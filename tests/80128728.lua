-- Begins with a state of 80128a58.
math.randomseed(570)
return function(case, gpr, memory)
    if case > 60 then return end
    -- A picture, packed without anything to be saved: its size, three bytes that say how pairs are written, and one run of bytes.
    local kind, plain, at, size = case % 3, 0x80010000, 0x80012000, 2400
    local words, stack = memory.u32(plain), memory.u32(tonumber(gpr[29]) + 16)
    for i = 0, size / 4 do words[i] = math.random(0, 0x7fffffff) end
    words[1], words[2] = 8 + kind, 12 + 512
    local pixels = memory.s16(plain + 8 + 524)
    pixels[4], pixels[5] = math.random(1, 20) * 2, math.random(1, 16)
    local bytes = memory.u8(at)
    memory.u32(at)[0] = 5 + size
    bytes[4], bytes[5], bytes[6], bytes[7], bytes[8] = 255, 128, 254, math.floor(size / 256), size % 256
    for i = 0, size - 1 do bytes[9 + i] = memory.u8(plain)[i] end
    gpr[4], gpr[5], gpr[6], gpr[7] = at, math.random(320, 900), math.random(0, 400), math.random(0, 0x7fff)
    stack[0], stack[1] = math.random(1, 256), math.random(0, 3) == 0 and 0 or 0x80014000
    return 'kind ' .. kind
end
