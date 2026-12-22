math.randomseed(509)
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
return function(case, gpr, memory)
    if case > 60 then return end
    local size = math.random(0, 6)
    gpr[4], gpr[5] = size * 4, 0x80010000
    local place, player = memory.s32(0x80010000), memory.s32(PLAYER + 0x6dc)
    for i = 0, 2 do place[i] = player[i] + math.random(-600, 600) end
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], 0x7fffffff)
    begin(memory, case)
    return 'size ' .. size
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    local actor = memory.u32(PLAYER + 0x1858)
    actor[0] = bit.bor(bit.band(actor[0], 0x7fffffff), frame % 7 == 6 and 0x80000000 or 0)
end, { shared = { 2800, 2720 } }
