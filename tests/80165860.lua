math.randomseed(96)
return function(case, _, memory)
    if case > 200 then return end
    for i = 0, 3 do memory.u8(0x801ccb34)[i] = math.random(0, 255) end
    memory.u8(0x801ccb38)[0], memory.u8(0x801ccb38)[1] = math.random(0, 1), math.random(0, 1) * 5
    local on = math.random(0, 3) > 0
    memory.u16(0x801afdf8)[0] = on and 1 or 0
    -- Where the library keeps the addresses it writes the levels to.
    for i = 0, 1 do
        memory.u32(0x801ac900 + i * 64 + 36)[0], memory.u32(0x801ac900 + i * 64 + 40)[0] = 0x80010000 + i * 4, 0x80010001 + i * 4
    end
    return on and 'on' or 'off'
end
