math.randomseed(299)
return function(case, _, memory)
    if case > 20 then return end
    -- Where the library keeps the addresses it writes the levels to.
    for i = 0, 1 do
        memory.u32(0x801ac900 + i * 64 + 36)[0], memory.u32(0x801ac900 + i * 64 + 40)[0] = 0x80010000 + i * 4, 0x80010001 + i * 4
    end
    for i = 0, 7 do memory.u8(0x80010000)[i] = math.random(1, 255) end
    return 'any'
end
