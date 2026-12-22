-- Begins with a state of 8013a208.
math.randomseed(653)
return function(case, gpr, memory)
    if case > 12 then return end
    gpr[5] = case % 4 + math.random(0, 3) * 0x10000
    -- The parts of the figure, at 801c15f0h, are where those of an actor at this address would be. With one of the four actors they would be written over it.
    gpr[4] = 0x801c1568
    memory.u16(tonumber(gpr[4]) + 0x6c)[0] = math.random(0, 7)
    -- No session has read a file of that kind. This one has the texture and the shapes of the model's, which begin at 92 there and at 176 here, and its first ten parts again and again.
    local from, to = tonumber(gpr[6]) + 92, 0x800e8000
    for i = 0, 83 do memory.u16(to)[i] = math.random(0, 0xffff) end
    gpr[6], to = to, to + 176
    for i = 0, 0x207f do memory.u32(to)[i] = memory.u32(from)[i] end
    from, to = from + 0x8080, to + 0x8080
    local first = from
    for part = 0, 27 do
        if part % 10 == 0 then from = first end
        local size = 2
        for _, record in ipairs { 32, 24, 56, 42 } do size = size + 2 + memory.u16(from + size)[0] * record end
        for i = 0, size - 1 do memory.u8(to)[i] = memory.u8(from)[i] end
        from, to = from + size, to + size
    end
    return 'any place'
end
