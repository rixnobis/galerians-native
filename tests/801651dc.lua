math.randomseed(341)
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
    if case > 300 then return end
    local player, image = 0x801c1778, 0x801c1778 + 6336
    gpr[5] = image
    memory.s16(image)[0] = 1
    animations(memory, image)
    flags(memory, image, 1, 0x40)
    flags(memory, player, 1, 1)
    memory.u16(player + 0x6e)[0], memory.u16(player + 0x70)[0] = math.random(0, 2), math.random(0, 7)
    memory.u16(player + 0x72)[0], memory.u16(player + 0x74)[0] = math.random(0, 90), math.random(1, 200)
    memory.s16(image + 0x80)[0] = math.random(0, 5)
    for i = 0, 2 do memory.s32(player + 0x17c8)[i] = math.random(-900 * 4096, 900 * 4096) end
    memory.u16(player + 0x1814)[0] = math.random(0, 4095)
    local x0, x1, y0, y1 = math.random(-900, 900), math.random(-900, 900), math.random(-900, 900), math.random(-900, 900)
    if math.random(0, 1) == 0 then y1 = y0 end
    if x1 == x0 then x1 = x0 + 1 end
    local mirror = memory.s32(0x801ccb10)
    mirror[0], mirror[1], mirror[2], mirror[3], mirror[4], mirror[5] = x0, x1, y0, y1, x1 - x0, y1 - y0
    mirror[6] = (x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0)
    return y0 == y1 and 'along x' or 'across'
end
