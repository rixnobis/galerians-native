math.randomseed(486)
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
local seed = 0
return function(case, gpr, memory)
    if case > 60 then return end
    seed = case
    gpr[4], gpr[5] = math.random(0, 1), PLAYER
    memory.s16(PLAYER + 0x1814)[0] = math.random(0, 4095)
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], 0x7fffffff)
    for i = 0, 2 do memory.s32(PLAYER + 0x6dc)[i] = memory.s32(PLAYER + 0x6dc)[i] + math.random(-600, 600) end
    return (gpr[4] == 1 and 'fly, ' or 'fall, ') .. begin(memory, case)
end, function(frame, memory)
    meanwhile(frame, memory)
    -- Now and then they stay where they are, or the actor isn't there to be seen.
    if seed % 5 == 0 then
        local flags, actor = memory.u32(FLAGS), memory.u32(PLAYER + 0x1858)
        flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x400)), frame % 7 < 3 and 0x400 or 0)
        actor[0] = bit.bor(bit.band(actor[0], 0x7fffffff), frame % 5 == 4 and 0x80000000 or 0)
    end
end, { shared = { 824, 672 } }
