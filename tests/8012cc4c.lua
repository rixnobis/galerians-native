math.randomseed(386)
local LOADING, TABLE = 0x801acbb8, 0x801bc7a0
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(LOADING)[0] = 0
    for i = 0, 12 do memory.s16(TABLE + i * 24)[0] = math.random(0, 25) end
    memory.s16(0x801bc158)[0] = math.random(5, 12)
    gpr[6] = math.random(0, 25)
    for i = 0, 12 do
        if memory.s16(TABLE + i * 24)[0] == gpr[6] then return 'is there' end
    end
    return 'is to be loaded'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
