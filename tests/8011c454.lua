math.randomseed(385)
local LOADING = 0x801acbb8
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(LOADING)[0] = 0
    memory.u32(0x801912fc)[0] = case % 4 == 0 and 0x10000 or case
    gpr[5] = math.random(0, 9)
    return 'with tasks'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
