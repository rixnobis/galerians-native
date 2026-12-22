math.randomseed(436)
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
    if case > 2000 then return end
    local actor = tonumber(gpr[4])
    animations(memory, actor)
    flags(memory, actor, 1, 0x40)
    local kind = one { 6, 6, 33, 21, 21, 31, 4, 9, 16, 18, 19, 0, 7, 36 }
    memory.s16(actor + 4)[0] = kind
    memory.s16(actor + 0x175a)[0] = one { 0, 60, 99, 100, 150, 199, 200, 250, 350, 399, 400, 600 }
    memory.u16(actor + 0x178a)[0], memory.u16(actor + 0x1768)[0] = math.random(0, 1), math.random(0, 3) == 0 and 1 or 0
    memory.u16(actor + 0x139a)[0], memory.u16(actor + 0x13a0)[0] = math.random(0, 3) == 0 and 1 or 0, math.random(0, 3) == 0 and 1 or 0
    memory.u32(actor + 0x1870)[0] = one { 0, 0, 0, 0, 2, 8 }
    memory.s16(actor + 0x1822)[0], memory.s16(actor + 0x1824)[0], memory.s16(actor + 0x1826)[0] = 50, math.random(1, 50), 0
    gpr[6] = one { 0, 5, 20, 49, 50, 60 }
    memory.u16(actor + 0x185c)[0] = one { 0, 12, 12, 14 }
    memory.u16(actor + 0x1786)[0], memory.u16(actor + 0x1788)[0] = math.random(0, 99), math.random(0, 90)
    memory.s16(0x80193250)[0] = math.random(0, 7)
    return 'kind ' .. kind
end
