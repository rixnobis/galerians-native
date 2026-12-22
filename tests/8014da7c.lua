math.randomseed(494)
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
local over = 0
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5] = math.random(0, 9) * 4, 0x80010000
    local turn, place, player = memory.s16(0x80010000), memory.s32(0x80010014), memory.s32(PLAYER + 0x6dc)
    for i = 0, 8 do turn[i] = math.random(-4096, 4096) end
    for i = 0, 2 do place[i] = player[i] + math.random(-600, 600) end
    memory.s16(0x801acc42)[0] = case % 5 == 0 and math.random(7, 10) or 255
    memory.u32(0x80193e10)[0] = case % 9 == 8 and 1 or 0
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], 0x7fff7fff)
    begin(memory, case)
    stop = case % 3 == 0 and math.random(10, 150) or 0
    over = case % 3 == 1 and math.random(1, 100) or 0
    return ({ [0] = 'the room is left', 'the actor is gone', 'to the end' })[case % 3]
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    local actor, flags = memory.u32(PLAYER + 0x1858), memory.u32(FLAGS)
    if frame == over then actor[0] = bit.bor(actor[0], 0x8000) end
    -- Now and then it stops for a frame, or doesn't get less.
    actor[0] = bit.bor(bit.band(actor[0], 0x7fffffff), frame % 13 == 4 and 0x80000000 or 0)
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x400)), frame % 17 == 9 and 0x400 or 0)
end, { shared = { 4000, 3520 } }
