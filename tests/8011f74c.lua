math.randomseed(431)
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
    if case > 40 then return end
    seed = case
    file(memory)
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    gpr[5] = math.random(0, 3) == 0 and math.random(0, 2) or 1
    local scene = tonumber(gpr[4])
    memory.u32(scene + 0xae8)[0] = math.random(0, 0x7fffffff)
    memory.u8(scene + 0x11)[0] = math.random(0, memory.u8(scene + 0x10)[0] - 1)
    memory.u16(0x801adc88)[0], memory.u16(0x801adc8a)[0] = 1, 0
    return gpr[5] == 1 and 'comes back' or 'not yet'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
