math.randomseed(257)
return function(case, gpr, memory)
    if case > 600 then return end
    local scene = gpr[4]
    gpr[5] = math.random(0, 9) == 0 and math.random(64, 500) or math.random(0, 63)
    memory.u32(scene + 0x6f8)[0], memory.u32(scene + 0x6f8)[1] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    memory.s16(scene + 0x7f6)[0] = math.random(0, 3) == 0 and math.random(38, 41) or math.random(0, 40)
    return 'any'
end
