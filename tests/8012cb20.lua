math.randomseed(397)
local LOADING, TASKS = 0x801acbb8, 0x801912fc

return function(case, gpr, memory)
    if case > 10 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.u16(0x801bc7a0)[0] = math.random(0, 0xffff)
    return 'any'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
