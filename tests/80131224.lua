math.randomseed(434)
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
    if case > 60 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local given = case % 3 == 0
    gpr[5] = given and math.random(1, 0xffff) or math.random(0, 3) * 0x10000
    gpr[6], gpr[7] = math.random(0, 100), 0x80191e5c + math.random(0, 3) * 8
    memory.u32(tonumber(gpr[4]))[0] = case % 4
    memory.u16(0x801af970)[0] = math.random(0, 2)
    return given and 'given' or 'part ' .. case % 4
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
