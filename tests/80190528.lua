math.randomseed(792)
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
local FIRST, NONE, HEAD = 0x801ebe28, 0x801ebde8, 0x801acbac
-- Some of the streams, one behind the other in any order.
local function streams(memory, n, list)
    local order = {}
    for i = 0, 31 do memory.s32(FIRST + i * 64)[8] = -1 end
    for i = 0, n - 1 do table.insert(order, math.random(1, i + 1), FIRST + i * 64) end
    if math.random(0, 3) == 0 then table.insert(order, math.random(1, n + 1), NONE) end
    local before = HEAD
    memory.u32(HEAD)[0] = 0
    for _, at in ipairs(order) do
        memory.u32(before)[0] = at
        memory.u32(at)[0], memory.u32(at)[1], memory.u32(at)[2] = 0, before, list()
        memory.u32(at)[5], memory.u32(at)[8] = math.random(0, 0xffff), at == NONE and 0xffffffff or (at - FIRST) / 64
        before = at
    end
    memory.u32(0x801acb48)[0] = n
    return order
end
return function(case, gpr, memory)
    if case > 100 then return end
    local blocks = heap(memory)
    local used = {}
    for i = 1, #blocks - 1 do if not blocks[i].free then table.insert(used, math.random(1, #used + 1), blocks[i].at + 8) end end
    local list, other = used[1], 0x80018000
    memory.u32(list)[0], memory.u32(list)[3] = case % 4 > 0 and 1 or 0, used[2]
    memory.u32(other)[0], memory.u32(0x801eb6c8)[0] = 1, math.random(0, 3)
    streams(memory, math.random(0, 6), function() return math.random(0, 1) == 0 and list or other end)
    gpr[4] = list
    return case % 4 > 0 and 'any' or 'another kind'
end
