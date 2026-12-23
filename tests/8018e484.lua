math.randomseed(804)
-- What asks for more than there is stops the game (stopWithError). So the heap has one free block here, between two that are in use, and everything fits.
local function heap(memory)
    local RING, first, free, last = 0x801e2260, 0x80012000, 0x80012010, 0x8001e000
    memory.u32(first)[0], memory.u32(first)[1] = 0xff000000 + first % 0x1000000, free
    memory.u32(free)[0], memory.u32(free)[1], memory.u32(free)[2], memory.u32(free)[3] = first % 0x1000000, last, RING, RING
    memory.u32(last)[0], memory.u32(last)[1] = 0xff000000 + free % 0x1000000, 0
    memory.u32(RING)[2], memory.u32(RING)[3] = free, free
end
return function(case, gpr, memory)
    if case > 100 then return end
    heap(memory)
    local bytes = case % 2
    local archive, file = 0x80010000, math.random(0, 30)
    memory.u32(archive)[21], memory.u16(archive)[56] = 0x80010100, file
    for i = 0, 40 do
        local entry = memory.u16(0x80010100 + i * 8)
        for k = 0, 3 do entry[k] = math.random(0, 6) end
        if bytes == 1 then entry[2] = math.random(0, 2) == 0 and 0 or math.random(1, 2047); if entry[1] == 0 then entry[1] = 1 end end
    end
    memory.u32(archive)[0] = bytes
    if case % 10 == 0 then memory.u32(archive)[21] = 0 end
    memory.u32(0x801e2288)[0] = case % 10 == 1 and 0x10 or math.random(0, 15)
    gpr[4], gpr[5], gpr[6], gpr[7] = archive, file + math.random(0, 1) * 65536, math.random(0, 1) * 0x80011000, math.random(0, 1) * 0x8018fb00
    return case % 10 == 0 and 'not open' or case % 10 == 1 and 'another one' or 'any'
end
