math.randomseed(738)
-- A list of some things, 16 bytes apart, and what is before the first one.
local LIST = 0x80010000
local function list(memory, n)
    local order = {}
    for i = 1, 8 do table.insert(order, math.random(1, i), LIST + i * 16) end
    order[0] = LIST
    for i = 0, n do
        memory.u32(order[i])[0], memory.u32(order[i])[1] = i < n and order[i + 1] or 0, i > 0 and order[i - 1] or 0
        memory.u32(order[i])[2] = math.random(0, 3)
    end
    return order
end
return function(case, gpr, memory)
    if case > 40 then return end
    local n = math.random(1, 7)
    gpr[4] = list(memory, n)[math.random(1, n)]
    return 'any'
end
