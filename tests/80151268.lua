-- Begins with a state of 80130c68.
math.randomseed(628)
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
local WORDS, OTHER = 0x8019360c, PLAYER + 6336
local base, speed, which, over, dies = {}, {}, 0, 0, 0
return function(case, gpr, memory)
    if case > 80 then return end
    -- The sound is one of the bank that state has loaded.
    memory.u32(OTHER + 0x1834)[0], memory.s16(OTHER + 0x1838)[0] = gpr[4], 0
    local player = memory.s32(PLAYER + 0x6dc)
    for i = 1, 6 do base[i], speed[i] = player[(i - 1) % 3] + math.random(-500, 500), math.random(-20, 20) end
    for i = 1, 6 do memory.s32(0x80010000)[i > 3 and i or i - 1] = base[i] end
    which, over, dies = math.random(0, 3), math.random(3, 40), case % 7 == 0 and math.random(2, 20) or 0
    for i = 0, 3 do memory.u32(WORDS)[i] = math.random(0, 3) end
    memory.u16(PLAYER + 0x185c)[0], memory.u32(0x80009010)[0] = 0, math.random(0, 0x7fffffff)
    local kind = math.random(0, 3)
    gpr[4], gpr[5] = 0x80010000, which + kind * 4 + math.random(0, 9) * 16
    return 'colour ' .. kind .. ', ' .. (dies > 0 and 'the player dies' or begin(memory, case))
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    for i = 1, 6 do memory.s32(0x80010000)[i > 3 and i or i - 1] = base[i] + frame * speed[i] end
    local word = memory.u32(WORDS + which * 4)
    word[0] = bit.bor(bit.band(word[0], 1), frame % 3 == 1 and 2 or 0)
    if frame >= over then word[0] = bit.band(word[0], 2) end
    if frame == dies then memory.u16(PLAYER + 0x185c)[0] = 24 end
end, { shared = { 1688, 1568 } }
