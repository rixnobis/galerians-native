math.randomseed(232)
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(memory.u32(0x801c0018)[0] + 40)[0] = case % 2
    -- The frame is there, and as short as it can be: the header, and then a code that ends it.
    local ring, index = memory.u32(0x801cded8)[0], memory.u32(0x801cdec4)[0]
    memory.u16(ring + index * 32)[0] = 2
    local data = memory.u16(ring + memory.u32(0x801cdedc)[0] * 32 + index * 2016)
    data[0], data[1], data[2], data[3] = 16 + case, 0x3800, 1, 2
    for i = 4, 64 do data[i] = 0x7fc0 end
    return 'any'
end
