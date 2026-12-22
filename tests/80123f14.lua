math.randomseed(394)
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

-- The file of a zone: a list of pictures, here all the same one.
local function pack(memory)
    math.randomseed(seed)
    local at = tonumber(memory.u32(0x80191318)[0])
    for i = 0, 31 do memory.u32(at)[i * 2 + 1] = 0x100 end
    picture(memory, at + 0x100, 129)
end
return function(case, gpr, memory)
    if case > 60 then return end
    seed = case
    pack(memory)
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local zones = memory.u8(tonumber(gpr[4]) + 0x10)[0]
    gpr[5], gpr[6] = math.random(0, zones), math.random(0, 1)
    memory.u16(0x801adc88)[0] = math.random(0, 7) == 0 and 0 or 1
    memory.u16(0x801adc8a)[0] = math.random(0, 7) == 0 and 1 or 0
    if gpr[5] == zones then return 'no such zone' end
    if memory.u16(0x801adc88)[0] == 0 or memory.u16(0x801adc8a)[0] == 1 then return 'not now' end
    return gpr[6] == 0 and 'reads the file' or 'has the file'
end, function(frame, memory)
    if frame ~= 7 then return end
    pack(memory)
    memory.u32(LOADING)[0] = 0
end
