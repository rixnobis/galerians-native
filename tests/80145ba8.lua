math.randomseed(533)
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
    flags(memory, actor, 1, 0x40)
    local near = math.random(0, 1) == 0
    for _, i in ipairs { 0, 2 } do
        local at, reach = math.random(-9000, 9000), near and 45 or 900
        memory.s32(actor + 0x17c8)[i] = at * 4096 + math.random(0, 4095)
        gpr[5 + i / 2] = at + math.random(-reach, reach)
    end
    memory.u16(actor + 0x1814)[0] = math.random(0, 4095)
    gpr[7] = math.random(0, 3) == 0 and 0xffffffff or math.random(0, 3) == 0 and memory.u16(actor + 0x1814)[0] or math.random(0, 4095)
    memory.u32(tonumber(gpr[29]) + 16)[0] = one { 0, 1, 0x10000 }
    return near and 'near' or 'far'
end
