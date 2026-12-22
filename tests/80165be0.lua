-- Begins with a state of 80128a58.
math.randomseed(643)
return function(case, gpr, memory)
    if case > 10 then return end
    -- The packed picture of that state is a file of a pack, and the one behind it is made up, packed without anything to be saved.
    local picture, pack, number, plain, at, size = tonumber(gpr[4]), 0x80010000, case % 2, 0x80011000, 0x80013000, 2400
    for i = 0, size / 4 do memory.u32(plain)[i] = math.random(0, 0x7fffffff) end
    memory.u32(plain)[1], memory.u32(plain)[2] = 8, 12 + 512
    local pixels, bytes = memory.s16(plain + 8 + 524), memory.u8(at)
    pixels[4], pixels[5] = 20, 8
    memory.u32(at)[0] = 5 + size
    bytes[4], bytes[5], bytes[6], bytes[7], bytes[8] = 255, 128, 254, math.floor(size / 256), size % 256
    for i = 0, size - 1 do bytes[9 + i] = memory.u8(plain)[i] end
    memory.u32(pack)[number * 2 + 1], memory.u32(pack)[number * 2 + 3] = (picture - pack) % 0x100000000, at - pack
    memory.u32(tonumber(gpr[29]) + 16)[0] = case % 3 == 0 and 0 or 0x80010100
    gpr[4], gpr[5], gpr[6], gpr[7] = pack, number, gpr[5] + 0x30000, gpr[6]
    return case % 3 == 0 and 'without' or 'with the information'
end
