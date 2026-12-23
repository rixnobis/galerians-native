math.randomseed(805)
-- What asks for more than there is stops the game (stopWithError). So the heap has one free block here, between two that are in use, and everything fits.
local function heap(memory)
    local RING, first, free, last = 0x801e2260, 0x80012000, 0x80012010, 0x8001e000
    memory.u32(first)[0], memory.u32(first)[1] = 0xff000000 + first % 0x1000000, free
    memory.u32(free)[0], memory.u32(free)[1], memory.u32(free)[2], memory.u32(free)[3] = first % 0x1000000, last, RING, RING
    memory.u32(last)[0], memory.u32(last)[1] = 0xff000000 + free % 0x1000000, 0
    memory.u32(RING)[2], memory.u32(RING)[3] = free, free
end
return function(case, gpr, memory)
    if case > 30 then return end
    heap(memory)
    local archive = tonumber(gpr[4])
    memory.u32(archive)[26], memory.u32(archive)[27] = math.random(0, 9), math.random(0, 3)
    memory.u16(archive)[57] = math.random(0, 2) == 0 and 0 or math.random(1, 2047)
    if memory.u32(archive)[27] == 0 and memory.u16(archive)[57] == 0 then memory.u16(archive)[57] = 9 end
    gpr[5] = case % 2 * 0x80018000
    return case % 2 == 0 and 'memory from the heap' or 'given'
end, nil, { drive = true }
