math.randomseed(125)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = 0x80010000
    for i = 0, 35 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    return 'random record'
end
