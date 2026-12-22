math.randomseed(72)
return function(case, gpr, memory)
    if case > 3000 then return end
    local player, kind = 0x801c1778, math.random(0, 9) == 0 and math.random(7, 255) or math.random(0, 7)
    gpr[4], gpr[5] = 0, 0x80010000
    memory.u32(0x80010000)[1] = kind + math.random(0, 255) * 256 + math.random(-1, 7) % 0x10000 * 0x10000
    gpr[6] = math.random(0, 3) + math.random(-1, 7) % 0x10000 * 0x10000
    memory.u16(player + 0x185c)[0] = math.random(0, 3)
    memory.u32(player + 0x1858)[0] = math.random(0, 0x3fff) + (math.random(0, 3) == 0 and 0x4000 or 0)
    memory.u16(player + 0x181e)[0] = math.random(0, 0xffff)
    memory.s16(0x801afdf4)[0] = math.random(0, 5)
    return kind < 1 and 'type 0' or kind > 6 and 'type over 6' or 'type ' .. kind
end
