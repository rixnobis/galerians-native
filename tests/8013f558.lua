math.randomseed(344)
-- One packed animation of two or three frames for every number, a frame of its own to be at, and a speed.
local function animations(memory, actor)
    local list, data = 0x80010000, 0x80011000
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
    for i = 0, 127 do memory.u32(list)[i * 2], memory.u32(list)[i * 2 + 1] = math.random(0, 0xffff), 0 end
    for i = 0, 5 do memory.u32(0x801bc7a0 + i * 24)[1], memory.u32(0x801bc7a0 + i * 24)[3] = list, data end
    memory.u32(actor + 0x78)[0], memory.u32(actor + 0x7c)[0] = 0x80010800, 0x80010800
    memory.u16(0x80010862)[0] = math.random(0, 0x7fff)
    memory.u32(actor + 0x84)[0] = 0x80010c00
    memory.s16(0x80010c04)[0] = math.random(-3, 200)
    memory.u16(actor + 0x70)[0] = math.random(0, 3)
end
local function one(list) return list[math.random(1, #list)] end
local function flags(memory, actor, ...)
    local value = 0x100000
    for _, bits in ipairs({ ... }) do value = bit.bor(value, math.random(0, 1) * bits) end
    memory.u32(actor + 0x1858)[0] = value
end
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor = tonumber(gpr[4])
    animations(memory, actor)
    flags(memory, actor, 1, 2, math.random(0, 3) == 0 and 0x20000 or 0)
    local kind, animation = one { 0, 36, 13, 14, 19, 21, 5, 9 }, one { 6, 7, 8, 9, 20, 21, 22, 23, 24, 25, 39, 78, 79, 78, 3 }
    memory.s16(actor + 4)[0], memory.s16(actor + 0x72)[0] = kind, animation
    local at = ({ [6] = 88, [7] = 66, [8] = 15, [9] = 11, [78] = one { 15, 30 }, [79] = one { 15, 30 } })[animation]
    local frame = 0x80012000 + (at or 0) * 100 + (math.random(0, 3) == 0 and 100 or 0)
    memory.u32(actor + 0x78)[0], memory.u32(actor + 0x7c)[0] = 0x80012000, frame
    memory.u16(frame + 0x62)[0] = math.random(0, 0x7fff)
    memory.u16(actor + 0x76)[0] = one { 0, 0, 0, 5, 10, 101 }
    memory.u32(actor + 0x1870)[0] = math.random(0, 5) == 0 and 0x20 or 0
    memory.s16(actor + 0x1824)[0] = one { 0, 0, 5, 50 }
    memory.u8(actor + 0x1758)[0] = one { 0, 0, 5, 1 }
    memory.u16(actor + 0x175c)[0], memory.u16(actor + 0x176a)[0] = math.random(0, 2), math.random(0, 1)
    memory.u16(actor + 0x1786)[0], memory.u16(actor + 0x1788)[0] = math.random(0, 99), math.random(0, 90)
    memory.u16(0x801af970)[0] = math.random(0, 1)
    memory.s16(0x80193250)[0] = math.random(0, 7)
    memory.u16(0x801adc8a)[0] = math.random(0, 1)
    return 'animation ' .. animation
end
