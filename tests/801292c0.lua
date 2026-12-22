math.randomseed(496)
-- The movie itself needs the disc drive, so there is no disc here, in the captured states either, and its name is shown instead.
local seed = 0
-- A file of sounds without a single bank in it: loading one waits for an interrupt. What it has is copied all the same.
local function file(memory)
    math.randomseed(seed)
    local at = memory.u32(tonumber(memory.u32(0x80191318)[0]))
    for i = 0, 400 do at[i] = math.random(0, 0x7fffffff) end
    at[0], at[1], at[2], at[3], at[4], at[6] = 16, math.random(0, 800), 0, math.random(0, 700), 0, 0
end
local DISC, BRIGHTNESS = 0x80193dfc, 0x801acc42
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

-- One file for all that is read here. A list of pictures, all the same one; a block of animations with its size at 800h; and a model, whose texture that all lies in,
-- with its colours and its 19 sets of shapes: the number of a palette, and four lists with a count each.
local function files(memory)
    math.randomseed(seed)
    local at = tonumber(memory.u32(0x80191318)[0])
    for i = 0, 31 do memory.u32(at)[i * 2], memory.u32(at)[i * 2 + 1] = math.random(0, 0xffff), 0x100 end
    picture(memory, at + 0x100, 129)
    memory.u32(at + 0x800)[0] = math.random(0, 75) * 4
    local shapes, n = memory.u16(at + 92 + 0x8000), 64
    for i = 0, 63 do shapes[i] = math.random(0, 0xffff) end
    for _ = 1, 19 do
        shapes[n], n = math.random(0, 3), n + 1
        for _, size in ipairs { 16, 12, 28, 21 } do
            local count = math.random(0, 2)
            shapes[n], n = count, n + 1
            for _ = 1, count * size do shapes[n], n = math.random(0, 255), n + 1 end
        end
    end
end

local SCENE, PLAYER = 0x801af308, 0x801c1778
local ANIMATION = PLAYER + 0x72
local drug, asked = 0, nil
return function(case, gpr, memory)
    if case > 100 then return end
    seed, drug, asked = case, case % 7, nil
    memory.u32(LOADING)[0], memory.u32(TASKS)[0], memory.u32(DISC)[0] = 0, 1, 0
    gpr[4] = SCENE
    memory.s16(0x801c1498)[0], memory.s16(0x801c149a)[0] = math.random(0, 12), drug
    for i = 0, 11 do memory.s16(SCENE + 0x7f8)[i] = math.random(-1, 6) end
    memory.u16(SCENE + 0x668)[0] = math.random(0, 1)
    memory.u32(SCENE)[0] = math.random(0, 1) * 2
    memory.s16(SCENE + 4)[0], memory.s16(SCENE + 12)[0] = math.random(4, 5), math.random(4, 5)
    -- Whether there has been a movie: all of them, or none.
    local seen = math.random(0, 2) > 0
    memory.u32(SCENE + 0x6bc)[0] = bit.bor(bit.band(memory.u32(SCENE + 0x6bc)[0], bit.bnot(0x1c0)), seen and 0x1c0 or 0)
    for i = 1, 3 do
        local actor = PLAYER + i * 6336
        memory.s16(actor + 4)[0] = math.random(0, 1) == 0 and 38 or -1
        memory.s16(actor + 0x13aa)[0] = math.random(0, 1)
    end
    memory.s16(ANIMATION)[0] = drug < 3 and 84 or drug == 4 and 87 or 86
    memory.u32(PLAYER + 0x1858)[0] = bit.band(memory.u32(PLAYER + 0x1858)[0], bit.bnot(0x2002))
    memory.s16(BRIGHTNESS)[0] = 0
    return 'drug ' .. drug
end, function(frame, memory)
    memory.u32(DISC)[0] = 0
    if memory.u32(LOADING)[0] ~= 0 and frame % 8 == 7 then
        if drug == 4 then file(memory) else files(memory) end
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    -- The animation: a frame of 100 bytes every other time, until it is over.
    local flags, at = memory.u32(PLAYER + 0x1858), frame % 60
    memory.u32(PLAYER + 0x7c)[0] = memory.u32(PLAYER + 0x78)[0] + math.floor(at / 2) * 100
    memory.s16(PLAYER + 0x76)[0] = at % 2 * 100
    flags[0] = bit.bor(bit.band(flags[0], bit.bnot(2)), at == 59 and 2 or 0)
    -- The text that is asked for is over after a while. By then it may be the next animation, which begins here and not by itself.
    local wants, runs = memory.u32(SCENE + 0x40), memory.u32(SCENE + 0x3c)
    if bit.band(wants[0], 4) ~= 0 then wants[0], runs[0], asked = bit.band(wants[0], bit.bnot(4)), bit.bor(runs[0], 4), frame end
    if asked and frame == asked + 5 then runs[0] = bit.band(runs[0], bit.bnot(4)) end
    if asked and frame == asked + 6 and memory.s16(ANIMATION)[0] == 84 then memory.s16(ANIMATION)[0] = 85 end
end, { withoutArguments = 0x80124dd8 }
