-- Begins with a state of 8014a5d0.
math.randomseed(629)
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
    if case > 40 then return end
    memory.u32(PLAYER + 0x1858)[0] = 0
    memory.u32(0x80009010)[0] = math.random(0, 0x7fffffff)
    for i = 0, 2 do memory.s32(PLAYER + 0x218)[i] = memory.s32(PLAYER + 0x6dc)[i] + math.random(-300, 300) end
    gpr[4], gpr[5] = math.random(-1, 40), PLAYER
    return begin(memory, case)
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x400)), frame % 11 == 5 and 0x400 or 0)
    memory.u32(PLAYER + 0x1858)[0] = frame % 17 == 7 and 0x80000000 or 0
end, { shared = { 3544, 3430 } }
