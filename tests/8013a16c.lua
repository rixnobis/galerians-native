math.randomseed(399)
local LOADING, TASKS = 0x801acbb8, 0x801912fc

return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    local kind = math.random(0, 28)
    memory.s16(tonumber(gpr[4]))[2] = kind
    if case % 10 == 0 then memory.s16(0x80192f18)[kind] = 0 end
    return case % 10 == 0 and 'no model' or 'any kind'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
