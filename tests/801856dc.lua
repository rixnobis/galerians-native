math.randomseed(702)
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
    local blocks = heap(memory)
    local one
    repeat one = blocks[math.random(2, #blocks - 1)] until not one.free
    gpr[4] = one.at + 8
    if case % 20 == 0 then gpr[4] = START - 8 elseif case % 20 == 1 then gpr[4] = blocks[#blocks].at + 16 end
    return case % 20 < 2 and 'not in it' or 'a block'
end
