math.randomseed(228)
return function(case, gpr, memory)
    if case > 400 then return end
    local actor = gpr[4]
    memory.u32(actor + 0x1858)[0] = math.random(0, 0x7fffffff)
    memory.u16(actor + 0x1816)[0] = math.random(0, 65535)
    for i = 0, 15 do
        for k = 0, 2 do memory.s16(actor + 0x88 + i * 244 + 0xc0)[k] = math.random(-4096, 4096) end
    end
    return 'any'
end
