math.randomseed(479)
local SCENE = 0x801af308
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

-- One file for all that is read here: a picture, which is the texture of a model as well, with its colours and the shapes of three parts behind it; and a block of animations, all of them the same one.
local function file(memory)
    math.randomseed(seed)
    local at = tonumber(memory.u32(0x80191318)[0])
    picture(memory, at, 129)
    for i = 4, 11 do memory.u32(at)[i] = 0 end
    memory.u32(at)[0], memory.u32(at + 0x800)[0] = 0, 400
    local bytes, n = memory.u8(at + 0x804), 0
    for i = 0, 399 do bytes[i] = math.random(0, 127) * 2 end
    bytes[51], bytes[103] = 0, 128
    local shapes = memory.u16(at + 0x8000)
    for i = 0, 63 do shapes[i] = math.random(0, 0xffff) end
    n = 64
    for _ = 1, 3 do
        shapes[n], n = math.random(0, 3), n + 1
        for _, size in ipairs { 16, 12, 28, 21 } do
            local count = math.random(0, 2)
            shapes[n], n = count, n + 1
            for _ = 1, count * size do shapes[n], n = math.random(0, 255), n + 1 end
        end
    end
end
-- Sounds, without a single bank in it: loading one waits for an interrupt.
local function sounds(memory)
    math.randomseed(seed)
    local at = memory.u32(tonumber(memory.u32(0x80191318)[0]))
    for i = 0, 400 do at[i] = math.random(0, 0x7fffffff) end
    at[0], at[1], at[2], at[3], at[4], at[6] = 16, math.random(0, 800), 0, math.random(0, 700), 0, 0
end
local PLAYER = 0x801c1778
return function(case, gpr, memory)
    if case > 40 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.u32(SCENE + 0xae8)[0] = bit.band(memory.u32(SCENE + 0xae8)[0], bit.bnot(0x80))
    memory.s16(PLAYER + 0x185c)[0], memory.s16(PLAYER + 0x72)[0] = 0, 68
    memory.s16(0x80193250)[0] = math.random(0, 6)
    for i = 0, 6 do memory.s16(0x801bfbe8 + i * 24)[10] = math.random(0, 9) end
    memory.s16(0x801ae214)[0] = math.random(0, 1)
    for i = 1, 3 do memory.s16(PLAYER + i * 6336)[2] = case % 2 == 0 and -1 or math.random(37, 38) end
    return case % 2 == 0 and 'alone' or 'with others'
end, function(frame, memory)
    if frame % 3 == 2 and memory.u32(LOADING)[0] ~= 0 then
        -- Which archive it is: the first argument of the task that reads.
        local archive = memory.u32(0x801d3198 + memory.u16(0x801eb580)[0] * 4096 - 4)[0]
        if archive == 0x801ad0c8 then
            sounds(memory)
        else
            file(memory)
            -- Both animations are the same one, from the start on.
            for i = 0, 15 do memory.u32(tonumber(memory.u32(0x80191318)[0]))[i] = 0 end
        end
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
    math.randomseed(seed * 1000 + frame)
    -- Its animation goes on, and ends now and then. The clock is faster than usual.
    memory.u32(PLAYER + 0x7c)[0] = memory.u32(PLAYER + 0x78)[0] + 100 * ({ 1, 2, 6, 10, 14 })[math.random(1, 5)]
    memory.s16(PLAYER + 0x76)[0] = math.random(0, 1) * 100 + math.random(0, 12)
    if frame % 9 == 0 then memory.u32(PLAYER + 0x1858)[0] = bit.bor(memory.u32(PLAYER + 0x1858)[0], 2) end
    memory.u16(0x801e2282)[0] = frame % 2 * 3
end, { withoutArguments = 0x80149f5c }
