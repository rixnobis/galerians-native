-- Begins with a state of 80130c68.
math.randomseed(631)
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
local BOSS, SCENE_WORD = PLAYER + 6336, 0xae8
local still, hit, weak = 0, 0, 0
return function(case, gpr, memory)
    if case > 60 then return end
    -- The one who burns is made like the player, with the bank that state has loaded.
    local from, to, bank = memory.u32(PLAYER), memory.u32(BOSS), tonumber(gpr[4])
    for actor = 1, 3 do
        for i = 0, 6336 / 4 - 1 do memory.u32(PLAYER + actor * 6336)[i] = from[i] end
        memory.s16(PLAYER + actor * 6336)[0] = actor
    end
    local x, z = memory.s32(PLAYER + 0x6dc)[0], memory.s32(PLAYER + 0x6dc)[2]
    for actor = 0, 3 do
        if actor ~= 1 then
            memory.s32(PLAYER + actor * 6336 + 0x218)[0], memory.s32(PLAYER + actor * 6336 + 0x220)[0] = x + math.random(-500, 500), z + math.random(-500, 500)
        end
        memory.s16(PLAYER + actor * 6336 + 0x1866)[0], memory.s16(PLAYER + actor * 6336 + 0x1768)[0] = math.random(0, 4) == 0 and 1 or 0, math.random(0, 3) == 0 and 1 or 0
        memory.u32(PLAYER + actor * 6336 + 0x1858)[0] = math.random(0, 5) == 0 and actor ~= 1 and 0x8000 or 0
        for slot = 0, 7 do memory.u32(PLAYER + actor * 6336 + 0x1880)[slot * 2], memory.s16(PLAYER + actor * 6336 + 0x1884)[slot * 4] = 0, math.random(0, 2) == 0 and slot or -1 end
    end
    memory.u32(BOSS + 0x1834)[0], memory.u16(BOSS + 0x176e)[0] = bank, 0
    memory.s16(BOSS + 0x72)[0], memory.u8(BOSS + 0x1758)[0] = 5, math.random(0, 6)
    memory.u16(BOSS + 0x185c)[0] = case % 3 == 0 and 12 or 1
    local room, far = memory.s16(0x80010000), case % 5 == 0 and 300 or 3000
    room[0], room[1], room[2], room[3] = x - far, z - far, far * 2, far * 2
    memory.u16(0x801adc82)[0], memory.u32(0x80009010)[0] = math.random(60, 128), math.random(0, 0x7fffffff)
    still, hit, weak = math.random(1, 30), case % 5 == 3 and math.random(5, 40) or 0, case % 5 == 4 and math.random(60, 120) or 0
    memory.s16(BOSS + 0x1824)[0] = 50
    gpr[4], gpr[5] = 0x80010000, BOSS
    local label = begin(memory, case)
    if case % 2 == 1 then pause, stop = 0, 0 end
    return hit > 0 and 'hit' or weak > 0 and 'loses its health' or label
end, function(frame, memory)
    if not FLAGS then return end
    meanwhile(frame, memory)
    memory.u32(FLAGS)[0] = bit.bor(bit.band(memory.u32(FLAGS)[0], bit.bnot(0x400)), frame % 31 == 5 and 0x400 or 0)
    memory.u32(BOSS + 0x1858)[0] = frame % 37 == 7 and 0x80000000 or 0
    memory.s16(BOSS + 0x72)[0] = frame >= still and frame < still + 3 and 88 or 5
    if frame == hit then memory.u16(BOSS + 0x176e)[0] = 2 end
    if frame == weak then memory.s16(BOSS + 0x1824)[0] = 0 end
end, { shared = { 3344, 3168 } }
