math.randomseed(796)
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
    memory.u32(0x801eb6c8)[0] = math.random(0, 3)
    memory.u32(0x80010000)[0], memory.u32(0x80010100)[0] = 1, 0
    local order = streams(memory, math.random(1, 6), function() return math.random(0, 3) > 0 and 0x80010000 or 0x80010100 end)
    gpr[4] = order[math.random(1, #order)]
    return gpr[4] == NONE and 'the one too many' or 'any'
end
