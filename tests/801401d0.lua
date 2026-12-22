-- Begins with a state of 801471f4.
math.randomseed(608)
local LOADING, TASKS, TABLE, FILE = 0x801acbb8, 0x801912fc, 0x801bc7a0, 0x80191318
local seed, last = 0, 0
-- A file of animations: 256 records, the size of what is behind them, and that.
local function file(memory, which)
    math.randomseed(seed * 100 + which)
    local at = memory.u32(tonumber(memory.u32(FILE)[0]))
    for i = 0, 511 do at[i] = math.random(0, 0x7fffffff) end
    at[512] = math.random(10, 300) * 4
    for i = 513, 600 do at[i] = math.random(0, 0x7fffffff) end
end
return function(case, gpr, memory)
    if case > 40 then return end
    seed, last = case, 0
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    file(memory, 0)
    for i = 0, 12 do memory.s16(TABLE + i * 24)[0] = math.random(-1, 8) end
    memory.s16(0x801bc158)[0], memory.s16(0x801bc15a)[0], memory.u32(0x80191800)[0] = 5, math.random(0, 60), 0x80030000
    for i = 0, 3 do
        memory.s16(0x801c1778 + i * 6336)[0], memory.s16(0x801c1778 + i * 6336 + 4)[0] = i, math.random(0, 2) == 0 and -1 or math.random(0, 9)
    end
    return 'any actors'
end, function(frame, memory)
    if frame % 8 ~= 7 or memory.u32(LOADING)[0] == 0 then return end
    file(memory, frame)
    memory.u32(LOADING)[0] = 0
    -- Another file can be read now.
    memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
end
