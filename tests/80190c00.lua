-- Begins with a state of 80190658, whose inputs these are, too.
math.randomseed(952)
local FIRST, NONE, HEAD = 0x801ebe28, 0x801ebde8, 0x801acbac
-- Some of the streams, one behind the other in any order.
local function streams(memory, n, list)
    local order = {}
    for i = 0, 31 do memory.s32(FIRST + i * 64)[8] = -1 end
    for i = 0, n - 1 do table.insert(order, math.random(1, i + 1), FIRST + i * 64) end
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
    local n = case % 5 == 0 and 32 or case % 5 == 1 and 31 or math.random(0, 30)
    streams(memory, n, function() return 0x80010000 end)
    if n < 31 and n > 3 then memory.s32(FIRST + math.random(0, n - 1) * 64)[8] = -1 end
    memory.u32(0x80010000)[0] = math.random(0, 2) > 0 and 1 or 0
    gpr[4], gpr[5] = 0x80010000, math.random(0, 0xffff)
    return n == 32 and 'all taken' or 'any'
end
