math.randomseed(497)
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
-- What the other tasks do: a fade gets to where it goes, a text is over after a while, and files come.
local function world(frame, memory, file)
    if frame % 4 == 0 then memory.s16(0x801acc40)[1] = memory.s16(0x801acc40)[0] end
    memory.u32(SCENE + 0x3c)[0] = bit.band(math.floor(frame / 5), 1) * 4
    if frame % 3 ~= 2 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
local FLAGS = SCENE + 0xae8
-- When it is made up, how many rooms there are before all is over, and for how many frames each.
local rooms, long = 1, 12
local top
return function(case, gpr, memory)
    if case > 12 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    rooms, long = math.random(1, 2), math.random(6, 20)
    memory.u32(SCENE + 0x248)[0] = math.random(0, 1)
    return 'any'
end, function(frame, memory)
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    memory.u32(TASKS)[0] = 1
    local flags = memory.u32(FLAGS)
    -- What is loaded for a room is there after a few frames, and then the room itself doesn't go on: there is nobody in it.
    if frame % 10 == 9 then flags[0] = bit.band(flags[0], bit.bnot(0x40)) end
    flags[0] = bit.bor(flags[0], 0x80)
    if bit.band(flags[0], 0x20) == 0 and frame % long == 0 then flags[0] = bit.bor(flags[0], frame > rooms * 60 and 0x1e or frame % 4 == 0 and 6 or 4) end
    if frame % 3 ~= 2 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end, { withoutArguments = true }
