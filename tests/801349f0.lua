math.randomseed(358)
return function(case, gpr, memory)
    if case > 300 then return end
    local scene, count = tonumber(gpr[4]), math.random(-1, 20)
    memory.s16(scene + 0x7f6)[0] = count
    for i = 0, 19 do memory.s16(scene + 0x7a4)[i] = math.random(-1, 25) end
    gpr[5] = math.random(-1, 25) % 0x100000000
    return 'any'
end
