math.randomseed(482)
local SCENE = 0x801af308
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
    if case > 20 then return end
    seed = case
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.s16(0x80191f74)[0], memory.u32(0x80193e08)[0] = case % 2, 1
    -- What is called in the file: nothing the first time, and then what gives back a word, which is -1 after a while.
    local first, again = memory.u32(0x801f8228), memory.u32(0x801f83f8)
    first[0], first[1] = 0x03e00008, 0                                       -- jr $ra; nop
    again[0], again[1], again[2], again[3] = 0x3c028001, 0x8c420000, 0x03e00008, 0   -- lui $v0, 0x8001; lw $v0, 0($v0); jr $ra; nop
    memory.s32(0x80010000)[0] = 0
    memory.u32(0x801fd6ec)[0] = 0x801bfa30
    return case % 2 == 0 and 'the first time' or 'again'
end, function(frame, memory, read)
    if frame == 20 + seed then memory.s32(0x80010000)[0] = -1 end
    if frame % 3 ~= 2 or memory.u32(LOADING)[0] == 0 then return end
    -- In the captured state it is the file from the disc.
    if seed == 0 then read() else file(memory) end
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end, { withoutArguments = 0x80184f4c, starts = { [0x801f83f8] = { 3, 15 } } }
