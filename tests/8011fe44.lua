math.randomseed(430)
-- The movie itself needs the disc drive, so there is no disc here, in the captured states either, and its name is shown instead.
local DISC, BRIGHTNESS = 0x80193dfc, 0x801acc42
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

-- One file for all that is read here. A list of pictures, all the same one; a block of animations with its size at 800h; and a model, whose texture that all lies in,
-- with its colours and its 19 sets of shapes: the number of a palette, and four lists with a count each.
local function file(memory)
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

return function(case, gpr, memory)
    if case > 60 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0], memory.u32(DISC)[0] = 0, 1, 0
    local scene, after = tonumber(gpr[4]), case % 3
    gpr[5], gpr[6], gpr[7] = ({ 2, 21, 22, 0, 5 })[math.random(1, 5)], math.random(0, 1), after + math.random(0, 1) * 0x10000
    memory.s16(BRIGHTNESS)[0] = math.random(0, 1) * 200
    for i = 0, 6 do memory.s16(0x801bfbe8 + i * 24 + 20)[0] = math.random(-1, 127) end
    for i = 0, 3 do memory.s16(0x801c1778 + i * 6336)[2] = math.random(0, 2) == 0 and -1 or math.random(0, 26) end
    -- A function that only zeroes a word of the scene.
    memory.u32(0x801adb30)[0] = math.random(0, 1) * 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = 0x03e00008, 0xac800000 + 0x880
    return 'after it ' .. after
end, function(frame, memory)
    memory.u32(DISC)[0] = 0
    if frame == 5 then memory.s16(BRIGHTNESS)[0] = 0 end
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
