math.randomseed(437)
return function(case, gpr, memory)
    if case > 300 then return end
    local actor = tonumber(gpr[4])
    local function one(list) return list[math.random(1, #list)] end
    local kind = case % 3 == 0 and 21 or math.random(0, 38)
    memory.s16(actor + 4)[0] = kind
    memory.s16(actor + 0x1788)[0] = kind == 21 and one { 79, 83, 90, 14, 78 } or one { -1, 12, 13, 14, 15, 35, 0, 16, 34, 36, -2, 79 }
    memory.u16(actor + 0x1786)[0], memory.u16(actor + 0x185c)[0] = math.random(0, 0xffff), math.random(0, 40)
    memory.s16(actor + 0x1824)[0] = one { 0, 0, 1, 50 }
    return kind == 21 and 'kind 21' or 'any kind'
end
