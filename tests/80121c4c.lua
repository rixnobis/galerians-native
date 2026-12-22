math.randomseed(391)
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
    if case > 4000 then return end
    local scene, actor = tonumber(gpr[4]), tonumber(gpr[5])
    animations(memory, actor)
    flags(memory, actor, 2, 1, 0x40, 0x100, 0x1000000)
    if math.random(0, 19) == 0 then memory.u32(actor + 0x1858)[0] = one { 0x20000, 8, 0x4000 } end
    hit(memory, actor)
    memory.u32(actor + 0x78)[0], memory.u32(actor + 0x7c)[0] = 0x80012000, 0x80012000
    for i = 0, 4 do
        memory.u16(0x80012060 + i * 100)[0] = one { 0, 0, 1, 2 }
        memory.u16(0x80012062 + i * 100)[0] = i == 4 and 0x8000 or one { 0, 0, 0x4000 }
    end
    local drug = math.random(0, 3)
    memory.u16(scene + 0x66c)[0] = drug
    memory.s32(scene + 0x670)[drug] = 500
    memory.u16(0x801af994)[0] = 2
    memory.u16(actor + 0x182e)[0], memory.u16(actor + 0x1830)[0] = one { 0, 100, 400 }, one { 0, 400 }
    memory.s16(0x80193250)[0] = math.random(0, 7)
    local state = one { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 20, 22, 24, 24, 24, 15 }
    memory.u16(actor + 0x185c)[0] = state
    -- What the four configurations of the pad have for an action: a few buttons at a time.
    local down, new = 0, 0
    for _ = 1, 3 do down = bit.bor(down, 2 ^ math.random(0, 15)) end
    if math.random(0, 3) == 0 then new = down end
    memory.u16(actor + 0x181c)[0], memory.u16(actor + 0x181e)[0] = down, new
    -- 100 is when an event can start, which has a test of its own.
    memory.u16(0x801af96c)[0] = one { 0, 40, 60, 99, 100 }
    memory.u16(0x801af970)[0] = one { 0, 0, 0, 1, 2 }
    memory.u16(scene + 0xa9c)[0] = math.random(0, 1)
    memory.u16(0x80191274)[0], memory.u16(0x80191280)[0], memory.s16(0x80191284)[0] = one { 0, 0, 1 }, one { 0, 0, 1 }, math.random(1, 8)
    memory.u16(0x8019322c)[0] = math.random(0, 1)
    memory.u16(0x801e2282)[0] = one { 0, 60, 7 }
    memory.u16(actor + 0x1812)[0] = math.random(0, 4095)
    memory.u16(actor + 0x175c)[0] = math.random(0, 2)
    for i = 0, 3 do memory.u16(0x801b24f8 + memory.s16(actor)[0] * 8)[i] = 68 + i * 3 end
    memory.u16(actor + 0x72)[0] = one { 68, 71, 74, 77, 47, 78 }
    if state == 24 then
        memory.u16(actor + 0x72)[0] = 80
        at(memory, actor, one { 60, 73, 5 }, 0)
    end
    -- Dying starts the end of the game, once; what that task gets as its second argument isn't followed here.
    memory.u16(0x801cad40)[0] = 1
    if math.random(0, 9) == 0 then memory.s16(actor + 0x1824)[0] = 0 end
    return 'state ' .. state
end
