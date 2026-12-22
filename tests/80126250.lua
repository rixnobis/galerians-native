math.randomseed(490)
local FLAGS, seed = 0x801af308 + 0xae8, 0
-- What there is in the room, and where the player is.
local function furnish(memory)
    local scene, player, list, boxes, events = 0x801af308, 0x801c1778, 0x80010400, 0x80010200, 0x80010000
    local busy = math.random(0, 7) == 0
    memory.u32(scene + 0x3c)[0] = math.random(0, 7) * 4 + (busy and 2 or 0) + math.random(0, 1)
    memory.u32(scene + 0x40)[0] = math.random(0, 7)
    memory.u16(scene + 0x24)[0] = math.random(0, 6)
    memory.u32(scene + 0x2c)[0], memory.u32(scene + 0x30)[0], memory.u32(scene + 0x34)[0] = list, events, boxes
    memory.s16(0x801af2a8)[0] = math.random(0, 7) == 0 and 1 or 0
    memory.s16(0x80191340)[0] = math.random(0, 3) == 0 and 0x100 or 0
    local x, z = math.random(-2000, 2000), math.random(-2000, 2000)
    memory.s32(player + 0x17bc)[0], memory.s32(player + 0x17c4)[0] = x, z
    memory.u16(player + 0x185c)[0] = math.random(0, 2)
    for i = 0, 5 do
        local box, event = memory.s16(boxes + i * 10), memory.u32(events + i * 16)
        box[1], box[2] = x - math.random(-1, 9) * 20, z - math.random(-1, 9) * 20
        box[3], box[4] = math.random(1, 10) * 20, math.random(1, 10) * 20
        local where = math.random(0, 1) == 0 and 0 or ({ 0x100, 0x200, 0x400, 0x900, 0xa00, 0xc00, 0x300 })[math.random(1, 7)]
        event[0] = math.random(0, 3) == 0 and 0x80126200 or 0
        event[1] = math.random(0, 7) + where + math.random(0, 2) * 0x10000
        event[2] = 0xffffffff
    end
    for n = 1, 3 do
        local actor = player + n * 6336
        memory.s16(list + 0x26 + n * 16)[0] = math.random(-1, 3)
        memory.u32(actor + 0x218)[0], memory.u32(actor + 0x220)[0] = (x + math.random(-250, 250)) % 0x100000000, (z + math.random(-250, 250)) % 0x100000000
    end
end
return function(case, gpr, memory)
    if case > 300 then return end
    seed, gpr[4] = case, 0x801af308
    memory.u32(FLAGS)[0] = bit.band(memory.u32(FLAGS)[0], bit.bnot(0x24))
    furnish(memory)
    return 'any'
end, function(frame, memory)
    math.randomseed(seed * 100 + frame)
    -- When the task begins the room isn't there yet.
    if seed == 0 and frame == 1 then furnish(memory) end
    -- Not looked at for a while, and over when the room is left.
    local flags = math.random(0, 3) == 0 and 0x20 or 0
    if frame > seed % 6 then flags = flags + 4 end
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x24)), flags)
end
