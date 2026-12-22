math.randomseed(457)
local SCENE, KEYPAD = 0x801af308, 0x801ad1c0
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local seed, loads = 0, 0
-- A picture as the game has it: what kind, where its colours and its pixels go, and those.
local function picture(memory, file, big)
    for i = 0, 400 do memory.u32(file)[i] = math.random(0, 0x7fffffff) end
    memory.u32(file)[1], memory.u32(file)[2] = 9, 12 + 512
    memory.u16(file)[6], memory.u16(file)[7] = math.random(0, 600), math.random(0, 239)
    local pixels = memory.s16(file + 8 + 524)
    pixels[2], pixels[3] = math.random(320, 800), math.random(0, 400)
    pixels[4], pixels[5] = ({ 20, 8, 40, big })[math.random(1, 4)], math.random(1, 8)
end

-- Packs it without a single pair: a table in which every code stands for itself, and then all bytes as they are.
local function pack(memory, at)
    math.randomseed(seed)
    local plain, size = 0x80010000, 1600
    picture(memory, plain, 32)
    local bytes = memory.u8(at)
    memory.u32(at)[0] = 5 + size
    bytes[4], bytes[5], bytes[6], bytes[7], bytes[8] = 255, 128, 254, math.floor(size / 256), size % 256
    for i = 0, size - 1 do bytes[9 + i] = memory.u8(plain)[i] end
end
-- The pictures of the keypad, all the same one, and then the one for the shadows.
local function file(memory)
    loads = loads + 1
    local at = tonumber(memory.u32(0x80191318)[0])
    if loads > 1 then return pack(memory, at) end
    math.randomseed(seed)
    for i = 0, 3 do memory.u32(at)[i * 2 + 1] = 0x100 end
    picture(memory, at + 0x100, 129)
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
    if case > 60 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    -- A zone without shades: there is nothing to be read for it.
    memory.u8(SCENE + 0x11)[0], memory.u32(SCENE + 0x18)[0] = 0, 0
    gpr[4], gpr[5], gpr[6], gpr[7] = SCENE, math.random(0, 2) * 3, math.random(0, 1), 1234567
    memory.u32(SCENE + 0x40)[0] = 0
    memory.s16(0x801acc42)[0], memory.s16(0x801acc40)[0] = 255, 255
    return case % 3 == 0 and 'the right number' or 'any keys'
end, function(frame, memory)
    if frame == 1 then loads = 0 end
    world(frame, memory, file)
    -- Buttons, any few of them at a time, and for some the number is typed all at once.
    math.randomseed(seed * 1000 + frame)
    memory.u16(0x801ac8e0)[0] = math.random(0, 2) == 0 and 2 ^ math.random(12, 15) or 0
    memory.u16(0x801ac8d8)[0] = math.random(0, 2) == 0 and memory.u16(0x801ac8e0)[0] or 0
    memory.u16(0x801ac8dc)[0] = math.random(0, 1) == 0 and math.random(0, 0xffff) or 0
    memory.s16(0x801afeda)[0] = math.random(1, 2)
    if seed % 3 == 0 and frame > 40 then
        memory.s32(KEYPAD + 0x4a4)[0], memory.s16(KEYPAD + 0x4a8)[0] = 1234567, math.random(0, 3) == 0 and 6 or 7
        memory.s16(KEYPAD + 0x4a0)[0], memory.s16(KEYPAD + 0x4a2)[0] = 0, 2
    end
end
