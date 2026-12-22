math.randomseed(242)
return function(case, gpr, memory)
    if case > 600 then return end
    local actor = tonumber(gpr[4])
    for i = 0, 11 do memory.u8(actor + 0x14)[i] = math.random(0, 255) end
    memory.s16(0x8019312c)[0] = math.random(0, 1)
    memory.u32(actor + 0x1858)[0] = (math.random(0, 3) == 0 and 0x10000 or 0) + (math.random(0, 3) == 0 and 0x80000000 or 0)
    -- isActive for a function, which only looks.
    for i = 0, 7 do memory.u32(actor + 0x1880 + i * 8)[0], memory.s16(actor + 0x1884 + i * 8)[0] = 0x80122664, math.random(0, 2) - 1 end
    return 'any'
end
