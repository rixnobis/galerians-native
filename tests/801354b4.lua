math.randomseed(474)
local SCENE = 0x801af308
local LOADING, TASKS = 0x801acbb8, 0x801912fc
-- A picture as the game has it: what kind, where its colours and its pixels go, and those.
local function picture(memory, file, big)
    for i = 0, 400 do memory.u32(file)[i] = math.random(0, 0x7fffffff) end
    memory.u32(file)[1], memory.u32(file)[2] = 9, 12 + 512
    memory.u16(file)[6], memory.u16(file)[7] = math.random(0, 600), math.random(0, 239)
    local pixels = memory.s16(file + 8 + 524)
    pixels[2], pixels[3] = math.random(320, 800), math.random(0, 400)
    pixels[4], pixels[5] = ({ 20, 8, 40, big })[math.random(1, 4)], math.random(1, 8)
end

local seed = 0
-- A picture that is packed without a single pair: a table in which every code stands for itself, and then all bytes as they are. It is all the pictures of the menu.
local function pack(memory)
    math.randomseed(seed)
    local at, plain, size = tonumber(memory.u32(0x80191318)[0]), 0x80010000, 1600
    for i = 0, 63 do memory.u32(at)[i * 2 + 1] = 0x200 + i % 4 * 0x700 end
    for i = 0, 3 do
        local file = at + 0x200 + i * 0x700
        picture(memory, plain, 32)
        memory.u32(plain)[1] = 8
        local bytes = memory.u8(file)
        memory.u32(file)[0] = 5 + size
        bytes[4], bytes[5], bytes[6], bytes[7], bytes[8] = 255, 128, 254, math.floor(size / 256), size % 256
        for k = 0, size - 1 do bytes[9 + k] = memory.u8(plain)[k] end
    end
end
-- Things to choose from: with pictures to look at, good for something here or not.
local ITEMS = { 0, 5, 12, 27, 28, 33, 36, 37, 39, 40 }
local top
return function(case, gpr, memory)
    if case > 60 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    gpr[4] = SCENE
    memory.u32(SCENE + 0xae8)[0] = bit.band(memory.u32(SCENE + 0xae8)[0], bit.bnot(0x80))
    memory.s32(SCENE + 0x66c)[0] = math.random(0, 2)
    memory.u32(SCENE + 0x6bc)[0] = math.random(0, 1) * 0x1000000
    local count = math.random(0, 9)
    memory.s16(SCENE + 0x7f6)[0] = count
    for i = 0, 39 do
        memory.s16(SCENE + 0x7a4)[i] = i < count and ITEMS[math.random(1, #ITEMS)] or -1
        memory.s16(SCENE + 0x700)[i * 2], memory.s16(SCENE + 0x700)[i * 2 + 1] = i * 32, 0
    end
    local others = math.random(0, 9)
    for i = 0, 11 do memory.s16(SCENE + 0x7f8)[i] = i < others and math.random(0, 6) or -1 end
    return 'any things'
end, function(frame, memory)
    -- What is drawn is taken from the end of a buffer, and each frame begins with all of it again.
    if frame == 1 then top = memory.u32(0x801aff5c)[0] end
    memory.u32(0x801aff5c)[0] = top
    memory.u32(0x801e258c)[0] = frame % 2
    if memory.u32(LOADING)[0] ~= 0 and frame % 3 == 2 then
        pack(memory)
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    -- Now and then a button, first any of those that move something.
    math.randomseed(seed * 1000 + frame)
    memory.u16(0x801ac8e0)[0] = math.random(0, 3) == 0 and 2 ^ math.random(12, 15) or 0
    memory.u16(0x801ac8dc)[0] = frame > 40 and math.random(0, 8) == 0 and 2 ^ math.random(0, 15) or 0
    -- The pages of what has some are looked at.
    if frame % 7 == 0 then memory.u32(0x801c15e0)[0] = 0 end
end
