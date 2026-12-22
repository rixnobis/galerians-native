math.randomseed(270)
return function(case, gpr, memory)
    if case > 100 then return end
    local file = 0x80012000
    for i = 0, 800 do memory.u32(file)[i] = math.random(0, 0x7fffffff) end
    local kind = case % 4
    memory.u32(file)[1] = kind + 8
    memory.u32(file)[2] = 12 + math.random(1, 64) * 4
    local pixels = file + 8 + memory.u32(file)[2]
    memory.s16(pixels)[2], memory.s16(pixels)[3] = math.random(0, 50) * 16, math.random(0, 400)
    memory.s16(pixels)[4], memory.s16(pixels)[5] = math.random(1, 16) * 2, math.random(1, 32)
    gpr[4], gpr[5], gpr[6] = file, math.random(0, 50) * 16, math.random(0, 400)
    gpr[7] = math.random(0, 30) + math.random(0, 500) * 64
    memory.u32(tonumber(gpr[29]) + 16)[0] = math.random(1, 16) * 2
    return 'kind ' .. kind
end
