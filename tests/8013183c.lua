-- Begins with a state of 8012fa98.
math.randomseed(587)
-- The shortest piece of music there is: the header, and the event that ends it.
local MUSIC = { 0x70, 0x51, 0x45, 0x53, 0, 0, 0, 1, 1, 0x80, 7, 0xa1, 0x20, 4, 2, 0, 0xff, 0x2f, 0 }
return function(case, gpr, memory)
    if case > 40 then return end
    local banks, which, volume = 0x80010000, math.random(0, 1), math.random(0, 127)
    local from = memory.u8(gpr[4] == 0 and 0x801bfa30 or gpr[4])
    for i = 0, 111 do memory.u8(banks)[i] = from[i] end
    for i, byte in ipairs(MUSIC) do memory.u8(0x80010200)[i - 1] = byte end
    memory.u32(banks + which * 28 + 0x10)[0] = 0x80010200
    gpr[4], gpr[5], gpr[6] = banks, which + math.random(0, 9) * 0x10000, volume + math.random(0, 9) * 0x10000
    return 'any'
end
