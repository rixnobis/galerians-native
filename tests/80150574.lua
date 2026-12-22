math.randomseed(246)
return function(case, gpr, memory)
    if case > 600 then return end
    local actor = tonumber(gpr[5])
    memory.s16(0x801cafa0)[0] = math.random(5, 8)
    memory.u32(0x801cafbc)[0] = math.random(0, 10)
    for i = 0, 2 do memory.s32(0x801cafb0)[i] = memory.s32(actor + 0x218)[i] + math.random(-800, 800) end
    gpr[6] = math.random(0, 7) + math.random(0, 1) * 0x20000
    return 'any'
end
