math.randomseed(395)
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
    local first, is = math.random(4, 14), case % 3 > 0
    local bank = 0x801bfa30 + first * 28
    memory.s16(0x801bfbd4)[0] = first
    memory.s16(bank)[0], memory.s16(bank)[1] = is and 176 or -1, math.random(0, 14)
    memory.u32(bank + 8)[0] = memory.u32(0x80191308)[0] + math.random(0, 0x4000)
    memory.s16(0x80191e88)[0], memory.u32(0x80191e8c)[0] = first + math.random(1, 3), math.random(0, 0x8000)
    memory.s32(0x801bf7e4)[0] = math.random(4, 14)
    gpr[5] = case % 2 == 0 and 176 or 178
    return is and 'others in its place' or 'no such bank'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
