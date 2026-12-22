math.randomseed(432)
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
    if case > 40 then return end
    seed = case
    memory.u32(TASKS)[0] = 1
    memory.u32(LOADING)[0] = case % 4 == 0 and 1 or 0
    -- Nothing is being read.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    memory.s16(0x80191e88)[0] = math.random(0, 14)
    memory.u32(0x80191e8c)[0] = math.random(0, 6) == 0 and 0x18f00 or 0x4000
    return case % 4 == 0 and 'not now' or 'loads'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
