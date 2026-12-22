math.randomseed(321)
return function(case, gpr, memory)
    if case > 300 then return end
    local actor, list, data = tonumber(gpr[4]), 0x80010000, 0x80011000
    -- One packed animation of two or three frames, for every number.
    local bytes, at, count = memory.u8(data), 100, math.random(1, 2)
    for i = 0, 99 do bytes[i] = math.random(0, 255) end
    for frame = 1, count do
        for _ = 1, 48 do
            bytes[at] = math.random(0, 127) * 2
            at = at + 1
        end
        for i = 0, 2 do bytes[at + i] = math.random(0, 255) end
        bytes[at + 3] = math.random(0, 127) + (frame == count and 128 or 0)
        at = at + 4
    end
    for i = 0, 99 do memory.u32(list)[i * 2], memory.u32(list)[i * 2 + 1] = math.random(0, 0xffff), 0 end
    for i = 0, 5 do memory.u32(0x801bc7a0 + i * 24)[1], memory.u32(0x801bc7a0 + i * 24)[3] = list, data end
    local kind = case % 3
    gpr[5] = kind == 0 and math.random(0, 67) or kind == 1 and math.random(68, 160) or 0x4000 + math.random(0, 90)
    memory.s16(actor + 0x80)[0] = math.random(0, 5)
    memory.u32(actor + 0x7c)[0] = 0x80010800
    memory.u16(0x80010862)[0] = math.random(0, 0x7fff)
    memory.u32(actor + 0x1858)[0] = 0x100000 + math.random(0, 0xfff) + (math.random(0, 9) == 0 and 0x20000 or 0)
    return ({ 'everybody\'s', 'its own', 'by the entry' })[kind + 1]
end
