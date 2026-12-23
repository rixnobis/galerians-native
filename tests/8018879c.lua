math.randomseed(802)
return function(case, gpr, memory)
    if case > 100 then return end
    local stack = tonumber(gpr[29])
    gpr[4] = math.random(0, 2)
    for i = 5, 7 do gpr[i] = math.random(-4000, 4000) end
    for i = 4, 6 do memory.s32(stack)[i] = math.random(0, 255) end
    for i = 0, 2 do memory.u32(0x801acaac)[i] = math.random(0, 1) end
    memory.u16(0x801acaa8)[0] = math.random(0, 4) > 0 and 1 or 0
    return 'any'
end
