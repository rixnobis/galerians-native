-- Begins with a state of 8015de90, and does what the test of that does.
math.randomseed(637)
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
return function(case, gpr, memory)
    if case > 30 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    -- A zone without shades: there is nothing to be read for it.
    memory.u8(SCENE + 0x11)[0], memory.u32(SCENE + 0x18)[0] = 0, 0
    gpr[4], gpr[5] = SCENE, math.random(0, 200)
    memory.u32(SCENE + 0x40)[0] = 0
    memory.u32(0x801afed8)[0] = case % 2 == 0 and 10 or math.random(0, 15)
    memory.u32(0x801cb370)[0] = math.random(0, 20)
    for i = 0, 3 do memory.u32(0x801c1778 + i * 6336 + 0x1858)[0] = math.random(0, 0x7fffffff) end
    return 'any flags'
end, function(frame, memory)
    world(frame, memory, file)
    memory.u32(0x801e258c)[0] = frame % 2
end
