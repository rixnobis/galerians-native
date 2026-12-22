math.randomseed(454)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local loads = 0
local seed = 0
-- A file of sounds without a single bank in it: loading one waits for an interrupt. What it has is copied all the same.
local function file(memory)
    math.randomseed(seed)
    local at = memory.u32(tonumber(memory.u32(0x80191318)[0]))
    for i = 0, 400 do at[i] = math.random(0, 0x7fffffff) end
    at[0], at[1], at[2], at[3], at[4], at[6] = 16, math.random(0, 800), 0, math.random(0, 700), 0, 0
end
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
return function(case, gpr, memory)
    if case > 20 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.s16(0x801912da)[0] = case % 4
    memory.u32(0x80191448)[0] = 0x80010000
    return 'part ' .. case % 4
end, function(frame, memory)
    if frame == 1 then loads = 0 end
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    -- Three times sounds, then the picture for the shadows, and texts, of which nothing is looked at.
    loads = loads + 1
    if loads <= 3 then file(memory) elseif loads == 4 then pack(memory, tonumber(memory.u32(0x80191318)[0])) end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
