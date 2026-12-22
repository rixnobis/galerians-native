math.randomseed(429)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
local SLOTS = 0x80190e94
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local number, same = math.random(0, 12), math.random(0, 1) == 0
    memory.s32(SLOTS + 8)[0] = same and number or number + 1
    gpr[4] = number + math.random(0, 3) * 0x10000
    return same and 'the same file' or 'another file'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
