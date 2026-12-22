-- Begins with a state of 80130c68.
math.randomseed(634)
local PLAYER, FLAGS = 0x801c1778, nil
-- What stops it for a while, or for good.
local pause, stop = 0, 0
local function begin(memory, case)
    FLAGS = tonumber(memory.u32(0x80193228)[0]) + 0xae8
    memory.u32(FLAGS)[0] = bit.band(memory.u32(FLAGS)[0], bit.bnot(0x84))
    memory.s16(0x80193250)[0] = math.random(1, 6)
    pause, stop = case % 4 == 1 and math.random(1, 8) or 0, case % 4 == 2 and math.random(1, 10) or 0
    return ({ [0] = 'to the end', 'with a pause', 'the room is left', 'to the end' })[case % 4]
end
local function meanwhile(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == pause then memory.u32(FLAGS)[0] = bit.bor(memory.u32(FLAGS)[0], 0x80) end
    if frame == pause + 3 and pause > 0 then memory.u32(FLAGS)[0] = bit.band(memory.u32(FLAGS)[0], bit.bnot(0x80)) end
    if frame == stop then memory.u32(FLAGS)[0] = bit.bor(memory.u32(FLAGS)[0], 4) end
end
local held = 5
return function(case, gpr, memory)
    if case > 100 then return end
    local actor, wide = PLAYER + 6336, case % 3 == 0 and 2000 or 300
    memory.u32(actor + 0x1834)[0] = tonumber(gpr[4])
    memory.s16(actor)[0], memory.u16(actor + 0x1814)[0], memory.u16(actor + 0x72)[0] = 1, math.random(0, 0xffff), math.random(0, 90)
    -- The code of a room that has this one isn't in that state, only in those of its own. Instead there is a function that writes down what it was given.
    for i, word in ipairs { 0x3c018001, 0xac240100, 0x03e00008, 0 } do memory.u32(0x801ecb18)[i - 1] = word end
    for i = 0, 2 do memory.s16(0x80010000)[i] = memory.s32(PLAYER + 0x218)[i] + math.random(-wide, wide) end
    memory.u16(PLAYER + 0x185c)[0] = ({ 0, 1, 24, 20, 21, 0, 0, 0 })[math.random(1, 8)]
    memory.u32(0x80009010)[0] = math.random(0, 0x7fffffff)
    gpr[4], gpr[5], held = math.random(0, 1), 0x80010000, math.random(4, 9)
    return (wide == 300 and 'near, ' or 'far, ') .. begin(memory, case)
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x400)), frame % held == 3 and 0x400 or 0)
end, { shared = { 2752, 2592 }, inTask = { [0x801ecb18] = true } }
