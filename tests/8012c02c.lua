math.randomseed(393)
local function byte() return math.random(0, 255) end
return function(case, gpr, memory)
    if case > 100 then return end
    local reader, sequence, data = 0x80010000, 0x80010100, memory.u16(0x80011000)
    gpr[4], gpr[5] = reader, sequence
    memory.u32(reader)[0], memory.u32(reader)[1] = 0x80011000, 0
    for i = 0, 15 do memory.u32(sequence)[i] = 0 end
    -- Where the palettes go, and room for the list of the ones that are read one by one.
    memory.u32(sequence)[8], memory.u32(sequence)[1] = 0x80010200, 0x80010300
    for i = 0, 63 do memory.u16(0x80010200)[i] = math.random(0, 400) end
    local at = 0
    local function put(value) data[at], at = value, at + 1 end
    local function some(lowest, highest, each)
        local count = math.random(lowest, highest)
        put(count)
        for _ = 1, count do each() end
    end
    local function nothing()
        for _ = 1, math.random(0, 2) do put(({ 0, 1, 8, 9, 10, 11, 12, 13, 15, 0xffff })[math.random(1, 10)]) end
    end
    nothing()
    -- What is uploaded has to start at a multiple of four.
    if at % 2 == 1 then put(0) end
    put(3)
    local palettes = math.random(1, 3)
    put(palettes)
    for _ = 1, palettes do
        local width, height = math.random(1, 8) * 2, math.random(1, 4)
        put(width)
        put(height)
        for _ = 1, width * height do put(math.random(0, 0xffff)) end
    end
    nothing()
    put(4)
    some(4, 8, function()
        put(byte() + math.random(0, palettes - 1) * 256)
        put(math.random(0, 15) + math.random(0, 3) * 256)
    end)
    nothing()
    put(5)
    some(0, 5, function() for _ = 1, 11 do put(math.random(0, 0xffff)) end end)
    put(6)
    some(0, 5, function()
        for _ = 1, 6 do put(math.random(0, 500)) end
        put(math.random(0, 3) + math.random(0, palettes - 1) * 256)
        put(math.random(0, 0xffff))
        put(math.random(0, 3))
        put(byte())
    end)
    put(14)
    some(0, 8, function() put(math.random(0, 0xffff)) put(math.random(0, 0xffff)) end)
    nothing()
    if at % 2 == 1 then put(0) end
    put(7)
    some(16, 16, function() put(math.random(0, 0xffff)) end)
    nothing()
    put(2)
    return 'one of everything'
end
