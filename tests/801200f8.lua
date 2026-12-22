-- Begins with a state of 8011e858, and does what the test of that does.
math.randomseed(552)
local SCENE = 0x801af308
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local seed = 0
-- A picture as the game has it: what kind, where its colours and its pixels go, and those.
local function picture(memory, file, big)
    for i = 0, 400 do memory.u32(file)[i] = math.random(0, 0x7fffffff) end
    memory.u32(file)[1], memory.u32(file)[2] = 9, 12 + 512
    memory.u16(file)[6], memory.u16(file)[7] = math.random(0, 600), math.random(0, 239)
    local pixels = memory.s16(file + 8 + 524)
    pixels[2], pixels[3] = math.random(320, 800), math.random(0, 400)
    pixels[4], pixels[5] = ({ 20, 8, 40, big })[math.random(1, 4)], math.random(1, 8)
end

-- One file for all that is read here: a picture, which is the texture of a model as well, with its colours and the shapes of three parts behind it; and a block of animations, all of them the same one.
local function file(memory)
    math.randomseed(seed)
    local at = tonumber(memory.u32(0x80191318)[0])
    picture(memory, at, 129)
    for i = 4, 11 do memory.u32(at)[i] = 0 end
    memory.u32(at)[0], memory.u32(at + 0x800)[0] = 0, 400
    local bytes, n = memory.u8(at + 0x804), 0
    for i = 0, 399 do bytes[i] = math.random(0, 127) * 2 end
    bytes[51], bytes[103] = 0, 128
    local shapes = memory.u16(at + 0x8000)
    for i = 0, 63 do shapes[i] = math.random(0, 0xffff) end
    n = 64
    for _ = 1, 3 do
        shapes[n], n = math.random(0, 3), n + 1
        for _, size in ipairs { 16, 12, 28, 21 } do
            local count = math.random(0, 2)
            shapes[n], n = count, n + 1
            for _ = 1, count * size do shapes[n], n = math.random(0, 255), n + 1 end
        end
    end
end
-- The file of a zone, a list of pictures, is needed instead when it is the archive of the part of the game that is read from: the task that reads has that for its first argument.
local function zoneFile(memory)
    local task = 0x801d3198 + memory.u16(0x801eb580)[0] * 4096
    local archive = memory.u32(0x80191290)[memory.u32(SCENE)[0]]
    if memory.u32(task - 8)[0] ~= archive and memory.u32(task - 4)[0] ~= archive then return false end
    math.randomseed(seed)
    local at = tonumber(memory.u32(0x80191318)[0])
    for i = 0, 31 do memory.u32(at)[i * 2 + 1] = 0x100 end
    picture(memory, at + 0x100, 129)
    return true
end
-- What the other tasks do: a fade gets to where it goes, a text is over after a while, and files come.
local function world(frame, memory, file)
    if frame % 4 == 0 then memory.s16(0x801acc40)[1] = memory.s16(0x801acc40)[0] end
    memory.u32(SCENE + 0x3c)[0] = frame >= 20 and frame < 75 and 4 or 0
    if frame % 3 ~= 2 or memory.u32(LOADING)[0] == 0 then return end
    if not zoneFile(memory) then file(memory) end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
local PLAYER = 0x801c1778
return function(case, gpr, memory)
    if case > 60 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    -- A zone without shades: there is nothing to be read for it.
    memory.u8(SCENE + 0x11)[0], memory.u32(SCENE + 0x18)[0] = 0, 0
    local things, place, isDark = 0x80190ed4, 0x80010400, case % 4 == 0
    local stack = memory.u32(tonumber(gpr[29]) + 16)
    local which = ({ 24, 40, 3 })[case % 3 + 1]
    gpr[4], gpr[5], gpr[6], gpr[7] = SCENE, which, math.random(0, 99), math.random(0, 7)
    stack[0] = math.random(0, 4) == 0 and 0 or place
    -- Whether a third part is blended is only said for things 24 and 40, and not in the dark.
    local thing = memory.u32(things + which * 16)
    thing[0], thing[2], thing[3] = math.random(1, 20), math.random(50, 150), math.random(1, (which == 3 or isDark) and 2 or 3)
    memory.u32(place)[0] = math.random(0, 1) * memory.u32(0x801bfa2c)[0]
    memory.s16(place)[2], memory.s16(place)[3] = 1, math.random(0, 3)
    memory.s16(place)[4], memory.s16(place)[5], memory.s16(place)[6], memory.s16(place)[7] = math.random(-900, 900), math.random(-900, 900), math.random(0, 4095), 0
    memory.u16(0x801af1f0)[0] = math.random(0, 1)
    memory.s16(0x801acc42)[0], memory.s16(0x801acc40)[0] = isDark and 0 or 255, isDark and 0 or 255
    for i = 0, 3 do memory.u32(PLAYER + i * 6336 + 0x1858)[0] = math.random(0, 1) * 0x80000000 + math.random(0, 1) * 0x400000 + math.random(0, 1) * 0x8000 end
    for i = 0, 11 do memory.s16(SCENE + 0x7f8)[i] = case % 5 < 2 and i > 5 and -1 or math.random(1, 60) end
    memory.u16(PLAYER + 0x185c)[0] = 0
    return (isDark and 'from the dark, ' or 'picks up, ') .. 'thing ' .. which
end, function(frame, memory)
    world(frame, memory, file)
    -- Its animation ends.
    if frame % 9 == 0 then memory.u32(PLAYER + 0x1858)[0] = bit.bor(memory.u32(PLAYER + 0x1858)[0], 2) end
end
