math.randomseed(455)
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

return function(case, gpr, memory)
    if case > 30 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    if case % 2 == 0 then memory.u32(0x80191468)[0] = 0 end
    return case % 2 == 0 and 'no pieces yet' or 'as it was'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    if frame == 7 then
        math.randomseed(seed)
        picture(memory, tonumber(memory.u32(0x80191318)[0]), 129)
    else
        sequence(memory)
    end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
