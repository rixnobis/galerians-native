math.randomseed(451)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local seed = 0
-- A file of sounds without a single bank in it: loading one waits for an interrupt. What it has is copied all the same.
local function file(memory)
    math.randomseed(seed)
    local at = memory.u32(tonumber(memory.u32(0x80191318)[0]))
    for i = 0, 400 do at[i] = math.random(0, 0x7fffffff) end
    at[0], at[1], at[2], at[3], at[4], at[6] = 16, math.random(0, 800), 0, math.random(0, 700), 0, 0
end
return function(case, gpr, memory)
    if case > 100 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local start = memory.s16(0x80010000)
    gpr[4] = 0x80010000
    for i = 0, 3 do
        local record = 18 + i * 8
        for k = 0, 7 do start[record + k] = math.random(-3000, 3000) end
        start[record], start[record + 1] = math.random(0, 40), math.random(0, 7) == 0 and -1 or math.random(0, 38)
        memory.s16(0x801af308 + 0x868)[start[record] * 2] = ({ -3, -2, -1, 0, 50, 90 })[math.random(1, 6)]
    end
    return 'any actors'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
