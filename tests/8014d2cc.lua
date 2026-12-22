math.randomseed(502)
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
local other = 0
return function(case, gpr, memory)
    if case > 70 then return end
    gpr[4], gpr[5] = case % 7, PLAYER
    memory.u16(PLAYER + 0x1786)[0] = math.random(1, 40)
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], 0x7fffffff)
    -- What the flames of kind 6 have for pictures, which nobody sets.
    for i = 0, 30 do memory.s16(tonumber(gpr[29]) - 144)[i] = math.random(-20, 7) end
    for i = 0, 2 do memory.s32(PLAYER + 0x6dc)[i] = memory.s32(PLAYER + 0x6dc)[i] + math.random(-600, 600) end
    -- Another one begins on the same actor.
    other = case % 5 == 0 and math.random(2, 30) or 0
    begin(memory, case)
    return 'kind ' .. case % 7
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    if frame == other then memory.u16(PLAYER + 0x1784)[0] = 77 end
    local flags, actor = memory.u32(FLAGS), memory.u32(PLAYER + 0x1858)
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x400)), frame % 9 == 4 and 0x400 or 0)
    actor[0] = bit.bor(bit.band(actor[0], 0x7fffffff), frame % 13 == 6 and 0x80000000 or 0)
end, { shared = { 2624, 2480 } }
