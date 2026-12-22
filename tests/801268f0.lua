math.randomseed(453)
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

-- The data of a sequence: any steps and places.
local function sequence(memory)
    math.randomseed(seed)
    local data, at = memory.u16(tonumber(memory.u32(0x80191318)[0])), 2
    local function put(value) data[at], at = value, at + 1 end
    data[0], data[1] = math.random(0, 0xffff), math.random(0, 0xffff)
    put(5)
    local steps = math.random(0, 5)
    put(steps)
    for _ = 1, steps * 11 do put(math.random(0, 0xffff)) end
    put(14)
    local places = math.random(0, 9)
    put(places)
    for _ = 1, places * 2 do put(math.random(0, 0xffff)) end
    put(2)
end

-- A picture that is packed without a single pair: a table in which every code stands for itself, and then all bytes as they are. It is all the pictures of a pack.
local function pack(memory)
    math.randomseed(seed)
    local at, plain, size = tonumber(memory.u32(0x80191318)[0]), 0x80010000, 1600
    for i = 0, 31 do memory.u32(at)[i * 2 + 1] = 0x100 end
    at = at + 0x100
    picture(memory, plain, 32)
    memory.u32(plain)[1] = 8
    local bytes = memory.u8(at)
    memory.u32(at)[0] = 5 + size
    bytes[4], bytes[5], bytes[6], bytes[7], bytes[8] = 255, 128, 254, math.floor(size / 256), size % 256
    for i = 0, size - 1 do bytes[9 + i] = memory.u8(plain)[i] end
end
return function(case, gpr, memory)
    if case > 30 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local scene, isNew = tonumber(gpr[4]), case % 2
    gpr[5] = isNew + math.random(0, 3) * 0x10000 + (isNew == 0 and math.random(0, 1) * 2 or 0)
    for i = 2, 7 do memory.u16(scene)[i] = math.random(0, 0xffff) end
    memory.s32(scene)[0] = math.random(0, 3)
    return isNew == 1 and 'a new game' or 'a saved one'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    if frame == 7 then pack(memory) else sequence(memory) end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
