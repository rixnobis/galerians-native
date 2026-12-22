math.randomseed(389)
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
    if case > 2000 then return end
    local actor = tonumber(gpr[4])
    animations(memory, actor)
    flags(memory, actor, 2, 1)
    hit(memory, actor)
    if math.random(0, 3) == 0 then memory.u16(actor + 0x176e)[0], memory.u8(actor + 0x1758)[0] = 2, 4 end
    local kind = one { 4, 6, 21, 5, 0 }
    memory.s16(actor + 4)[0] = kind
    memory.u16(actor + 0x72)[0] = one { 16, 16, 17, 18, 19, 91, 92, 33, 88, 11, 11, 78, 3 }
    memory.u16(actor + 0x175c)[0] = one { 0, 0, 1, 40 }
    memory.u16(actor + 0x181e)[0] = math.random(0, 0xffff)
    memory.u16(actor + 0x1786)[0], memory.u16(actor + 0x1788)[0] = math.random(0, 99), math.random(0, 90)
    at(memory, actor, 1, one { 0, 0x8000 })
    memory.u16(0x801e2282)[0] = one { 0, 60, 7 }
    memory.s16(0x80193250)[0] = math.random(0, 7)
    return 'kind ' .. kind
end
