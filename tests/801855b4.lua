math.randomseed(701)
-- A heap of its own: blocks in a row, some free, but never two next to each other, and one in use at each end. The free ones are in the ring in any order.
local RING, START = 0x801e2260, 0x80010000
local function heap(memory)
    local n, at, blocks, free = math.random(3, 12), START, {}, {}
    for i = 0, n + 1 do
        local isFree = i > 0 and i <= n and not (blocks[i] and blocks[i].free) and math.random(0, 1) == 0
        blocks[i + 1] = { at = at, free = isFree }
        if isFree then table.insert(free, math.random(1, #free + 1), at) end
        at = at + 8 + math.random(2, 60) * 4
    end
    blocks[n + 3] = { at = at }
    for i, block in ipairs(blocks) do
        local before = i > 1 and blocks[i - 1].at or block.at
        memory.u32(block.at)[0] = bit.band(before, 0xffffff) + (block.free and 0 or 0xff000000)
        memory.u32(block.at)[1] = i < #blocks and blocks[i + 1].at or 0
    end
    local ring = { RING }
    for _, one in ipairs(free) do table.insert(ring, one) end
    for i, one in ipairs(ring) do
        memory.u32(one)[2], memory.u32(one)[3] = ring[(i - 2) % #ring + 1], ring[i % #ring + 1]
    end
    memory.u32(0x801e2258)[0], memory.u32(0x801e225c)[0] = START, at - START
    return blocks, free
end
return function(case, gpr, memory)
    if case > 400 then return end
    local blocks, free = heap(memory)
    while #free == 0 do blocks, free = heap(memory) end
    -- Something that fits: into one of them exactly, with a few bytes to spare, or anything smaller.
    local one = free[math.random(1, #free)]
    local room = memory.u32(one)[1] - one - 8
    gpr[4] = case % 3 == 0 and room or case % 3 == 1 and math.max(room - math.random(0, 24), 1) or math.random(0, room)
    return case % 3 == 0 and 'exactly' or case % 3 == 1 and 'nearly' or 'smaller'
end
