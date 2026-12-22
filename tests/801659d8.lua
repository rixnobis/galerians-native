math.randomseed(50)
return function(case, _, memory)
    if case > 3000 then return end
    memory.u32(0x801ccb30)[0] = 0x80010000
    for i = 0, 47 do memory.u8(0x80010000)[i] = i % 4 == 0 and math.random(0, 3) or math.random(0, 255) end
    if case > 2000 then
        -- A pattern with a tail of empty steps, the way a short one would be.
        for i = math.random(1, 9), 11 do memory.u8(0x80010000)[i * 4] = 0 end
    end
    for i = 0, 3 do memory.u8(0x801ccb34)[i] = math.random(0, 255) end
    local playing, on = math.random(0, 19) > 0 and 1 or math.random(-1, 2), math.random(0, 19) > 0 and 1 or 0
    memory.s16(0x80193dec)[0] = case % 100 == 0 and 0x7fff or math.random(0, 3)
    memory.s16(0x80193dee)[0] = math.random(0, 7)
    memory.s16(0x80193df2)[0] = playing
    memory.s16(0x801afdf8)[0] = on
    return (playing ~= 1 or on == 0) and 'off' or case > 2000 and 'short pattern' or 'full pattern'
end
