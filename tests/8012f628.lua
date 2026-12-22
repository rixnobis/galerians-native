-- Begins with a state of 801471f4.
math.randomseed(580)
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
    local count = math.random(1, 14)
    local bank = 0x801bfa30 + (count - 1) * 28
    memory.s16(bank)[1], memory.u32(bank)[3], memory.u32(bank)[6] = math.random(0, 14), math.random(0, 0x1000), math.random(0, 0x1000)
    memory.s16(0x80191e88)[0], memory.u32(0x80191e8c)[0] = count, case % 4 == 0 and 0x19f00 or math.random(0x1000, 0x8000)
    gpr[4] = 0x80010000
    return case % 4 == 0 and 'no room' or 'room'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
