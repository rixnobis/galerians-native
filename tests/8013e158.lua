math.randomseed(382)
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
-- One in eight is hit.
local function hit(memory, actor)
    memory.u32(0x801912c4)[0] = 0
    memory.u16(actor + 0x176e)[0] = math.random(0, 7) == 0 and 2 or 0
    memory.u8(actor + 0x1758)[0] = one { 7, 8, 11 }
    memory.s16(actor + 0x1774)[0] = 1
    memory.s16(actor + 0x1824)[0], memory.s16(actor + 0x1826)[0] = 50, 0
end
local function at(memory, actor, frame, marks)
    memory.u32(actor + 0x78)[0], memory.u32(actor + 0x7c)[0] = 0x80012000, 0x80012000 + frame * 100
    memory.u16(0x80012000 + frame * 100 + 0x62)[0] = marks
    memory.u16(actor + 0x76)[0] = one { 0, 0, 5, 10 }
end
return function(case, gpr, memory)
    if case > 1500 then return end
    local scene, actor = tonumber(gpr[4]), tonumber(gpr[5])
    animations(memory, actor)
    flags(memory, actor, 2, 1, 0x40, 0x400)
    hit(memory, actor)
    local drug = math.random(0, 3)
    memory.u16(scene + 0x66c)[0] = drug
    memory.s32(scene + 0x670)[drug] = math.random(0, 7) == 0 and 0 or 500
    memory.u16(0x801af970)[0] = math.random(0, 7) == 0 and 1 or 0
    memory.u16(0x801af994)[0] = 2
    memory.u16(actor + 0x182e)[0] = one { 0, 100, 400, 520, 577, 600 }
    memory.u16(actor + 0x1830)[0] = one { 0, 400 }
    memory.u16(actor + 0x181c)[0] = math.random(0, 0xffff)
    memory.s16(0x80193250)[0] = math.random(0, 7)
    memory.u16(actor + 0x72)[0] = one { 56, 62, 57 }
    memory.u16(actor + 0x176c)[0] = math.random(0, 5)
    at(memory, actor, one { 4, 6, 3, 1, 0 }, 0)
    return 'drug ' .. drug
end
