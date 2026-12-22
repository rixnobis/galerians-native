math.randomseed(51)
return function(case, gpr, memory)
    if case > 500 then return end
    gpr[4] = 0x80010000
    for i = 0, 31 do memory.u8(0x80010000)[i] = math.random(0, 255) end
    for i = 0, 63 do memory.u8(0x80012000)[i] = math.random(0, 255) end
    memory.u32(0x80010000)[0] = 0x80010100
    memory.u32(0x80010100)[0] = math.random(0, 0xff) * 0x1000000 + math.random(0, 0x7ffff) * 4
    memory.u32(0x801aff5c)[0] = 0x80012040
    return 'random'
end
