-- Begins with a state of 8014a5d0.
math.randomseed(632)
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
local actor, out, ends = PLAYER, 0, 0
return function(case, gpr, memory)
    if case > 60 then return end
    for i = 0, 3 do
        local one = PLAYER + i * 6336
        memory.s16(one)[0] = i
        for slot = 0, 7 do memory.u32(one + 0x1880)[slot * 2], memory.s16(one + 0x1884)[slot * 4] = 0, math.random(0, 2) == 0 and slot or -1 end
    end
    memory.u32(actor + 0x1858)[0], memory.u16(actor + 0x185c)[0] = 0, 1
    memory.s16(actor + 0x1768)[0], memory.s16(actor + 0x1786)[0] = case % 10 == 0 and 1 or 0, 20
    memory.u32(0x80009010)[0] = math.random(0, 0x7fffffff)
    gpr[4], gpr[5] = math.random(0, 1), actor
    out, ends = case % 5 == 3 and math.random(1, 80) or 0, case % 5 == 4 and math.random(1, 100) or 0
    local label = begin(memory, case)
    if case % 2 == 1 then pause, stop = 0, 0 end
    return case % 10 == 0 and 'burns already' or out > 0 and 'goes out' or ends > 0 and 'is stopped' or label
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x400)), frame % 31 == 5 and 0x400 or 0)
    if frame == out then memory.s16(actor + 0x1786)[0] = 0 end
    if frame == ends then memory.u32(actor + 0x1858)[0] = 0x80000000 end
end, { shared = { 2776, 2672 } }
