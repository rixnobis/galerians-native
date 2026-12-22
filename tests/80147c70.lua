math.randomseed(483)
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

-- The file, which isn't there before it is read. What there is of a picture in the format TIM: colours at any place, and the rectangle of the pixels.
local function tim(memory, colourKind)
    local at = tonumber(memory.u32(0x80191318)[0])
    local file, width, height = memory.u32(at), math.random(1, 12), math.random(1, 24)
    file[0], file[1] = 0x10, colourKind + 8
    local count = colourKind == 0 and 16 or 256
    file[2] = 12 + count * 2
    memory.u16(at + 12)[0], memory.u16(at + 12)[1] = math.random(0, 40) * 16, math.random(0, 511)
    memory.u16(at + 16)[0], memory.u16(at + 16)[1] = count, 1
    for i = 0, count - 1 do memory.u16(at + 20)[i] = math.random(0, 0xffff) end
    at = at + 20 + count * 2
    memory.u32(at)[0] = 12 + width * height * 2
    memory.u16(at + 4)[0], memory.u16(at + 4)[1] = math.random(0, 900), math.random(0, 480)
    memory.u16(at + 8)[0], memory.u16(at + 8)[1] = width, height
end

local SCENE, PLAYER = 0x801af308, 0x801c1778
local seed, loads = 0, 0
return function(case, gpr, memory)
    if case > 40 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.u32(PLAYER + 0x7c)[0] = 0x80010800
    memory.u16(0x80010862)[0] = 0
    memory.s16(0x801af300)[0] = case % 4 == 0 and 0 or 1
    -- In a place where going on doesn't start the sound of the library anew, which waits for an interrupt.
    memory.u32(SCENE)[0], memory.s16(SCENE)[6] = 2, 4
    return case % 4 == 0 and 'nothing to go on with' or 'asks'
end, function(frame, memory)
    if frame == 1 then loads = 0 end
    math.randomseed(seed * 1000 + frame)
    memory.u32(0x801e258c)[0] = frame % 2
    if frame == 6 then memory.u16(0x80010862)[0] = 0x8000 end
    -- The picture comes, stays and goes faster than usual.
    local step = memory.s16(0x801cb49c)[0]
    if step == 1 then memory.s16(0x801cb49e)[0] = 124 end
    if step == 3 then memory.s16(0x801cb4a0)[0] = 0 end
    if step == 4 then memory.s16(0x801cb49e)[0] = 4 end
    if frame % 4 == 0 then memory.s16(0x801acc40)[1] = memory.s16(0x801acc40)[0] end
    -- Now and then there is no button for a long time.
    memory.u16(0x801ac8dc)[0] = frame > (seed % 3 == 2 and 200 or 80) and math.random(0, seed % 3 + 1) == 0 and 2 ^ math.random(0, 15) or 0
    if frame % 3 ~= 2 or memory.u32(LOADING)[0] == 0 then return end
    loads = loads + 1
    math.randomseed(seed * 100 + loads)
    if loads == 1 then
        tim(memory, 0)
    else
        local at = tonumber(memory.u32(0x80191318)[0])
        picture(memory, at, 32)
        memory.u32(at)[1] = 8
    end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end, { shared = { 336, 240 } }
