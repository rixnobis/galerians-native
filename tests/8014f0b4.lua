-- Begins with a state of 8014a5d0.
math.randomseed(627)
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
local base, speed = { 0, 0, 0 }, { 0, 0, 0 }
return function(case, gpr, memory)
    if case > 60 then return end
    local which, player = math.random(0, 3), memory.s32(PLAYER + 0x6dc)
    for i = 1, 3 do
        base[i], speed[i] = player[i - 1] + math.random(-300, 300), math.random(-30, 30)
        memory.s32(0x80010000)[i - 1] = base[i]
    end
    memory.u32(0x80009010)[0] = math.random(0, 0x7fffffff)
    memory.u32(PLAYER + which * 6336 + 0x1858)[0] = 0
    memory.s16(0x801acc42)[0] = case % 5 == 0 and 3 or 255
    gpr[4], gpr[5] = math.random(1, 90) * 4 + which, 0x80010000
    return begin(memory, case)
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    for i = 1, 3 do memory.s32(0x80010000)[i - 1] = base[i] + frame * speed[i] + frame * frame % 7 end
    memory.s16(0x801acc42)[0] = frame > 9 and 255 or memory.s16(0x801acc42)[0]
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x400)), frame % 11 == 5 and 0x400 or 0)
end, { shared = { 2744, 2624 } }
