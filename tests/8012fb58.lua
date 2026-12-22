-- Begins with a state of 8012fa98, and does what the test of that does.
-- The shortest piece of music there is: the header, and the event that ends it.
local MUSIC = { 0x70, 0x51, 0x45, 0x53, 0, 0, 0, 1, 1, 0x80, 7, 0xa1, 0x20, 4, 2, 0, 0xff, 0x2f, 0 }
return function(case, gpr, memory)
    if case > 24 then return end
    local banks, music = 0x80010000, case % 3 == 0
    if case % 2 == 0 then
        gpr[4] = 0
        banks = 0x801bfa30
    else
        local from = memory.u8(gpr[4] == 0 and 0x801bfa30 or gpr[4])
        for i = 0, 111 do memory.u8(banks)[i] = from[i] end
        gpr[4] = banks
    end
    gpr[5], gpr[6], gpr[7] = case % 2, case % 4, (case % 5 - 1) % 0x100000000
    if music then
        for i, byte in ipairs(MUSIC) do memory.u8(0x80010200)[i - 1] = byte end
        memory.u32(banks + case % 2 * 28 + 0x10)[0] = 0x80010200
    end
    return music and 'music' or 'as captured'
end
