math.randomseed(371)
return function(case, gpr, memory)
    if case > 600 then return end
    local scene, count = tonumber(gpr[4]), math.random(-1, 20)
    memory.s16(scene + 0x7f6)[0] = count
    for i = 0, 20 do memory.s16(scene + 0x7a4)[i] = (i * 7 + case) % 64 end
    gpr[5] = math.random(0, 9) == 0 and math.random(64, 500) or math.random(0, 63)
    memory.u32(scene + 0x6f8)[0], memory.u32(scene + 0x6f8)[1] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
