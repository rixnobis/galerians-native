math.randomseed(398)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local TABLE = 0x801bc7a0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local actor, kind = tonumber(gpr[4]), math.random(0, 26)
    memory.s16(actor)[0], memory.s16(actor)[2] = math.random(0, 3), kind
    local number, there = memory.s16(0x801917b0)[kind], math.random(0, 1) == 0
    for i = 0, 12 do memory.s16(TABLE + i * 24)[0] = -1 end
    if there then memory.s16(TABLE + math.random(0, 12) * 24)[0] = number end
    return there and 'is there' or 'is to be loaded'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
