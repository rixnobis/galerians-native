math.randomseed(545)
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
local thrower, still = 0, 9
return function(case, gpr, memory)
    if case > 60 then return end
    thrower = tonumber(gpr[5])
    gpr[4] = math.random(0, 30)
    memory.u16(thrower + 0x1814)[0] = math.random(0, 4095)
    memory.u32(thrower + 0x1858)[0] = bit.band(memory.u32(thrower + 0x1858)[0], 0x7fffffff)
    -- The player is somewhere around.
    local far = case % 3 == 0 and 4000 or 1000
    for _, i in ipairs { 0, 2 } do memory.s32(PLAYER + 0x218)[i] = memory.s32(thrower + 0x9b8)[i] + math.random(-far, far) end
    memory.u16(PLAYER + 0x185c)[0] = ({ 0, 1, 24, 20, 21, 0, 0, 0 })[math.random(1, 8)]
    still = math.random(4, 20)
    begin(memory, case)
    return far == 1000 and 'near' or 'far'
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    local flags, actor = memory.u32(FLAGS), memory.u32(thrower + 0x1858)
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(0x400)), frame % still == 3 and 0x400 or 0)
    actor[0] = bit.bor(bit.band(actor[0], 0x7fffffff), frame % 23 == 6 and 0x80000000 or 0)
end, { shared = { 3944, 3720 } }
