-- Begins with a state of 801471f4.
math.randomseed(577)
local LOADING, TASKS, TABLE = 0x801acbb8, 0x801912fc, 0x801bc7a0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    for i = 0, 12 do memory.s16(TABLE + i * 24)[0] = math.random(44, 60) end
    gpr[4], gpr[5] = 0x80010000, 0x80014000
    memory.s16(0x80010000)[0] = math.random(-1, 11)
    for i = 0, 12 do
        if memory.s16(TABLE + i * 24)[0] == 54 then return 'is there' end
    end
    return 'is to be loaded'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
