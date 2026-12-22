math.randomseed(278)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 500 then return end
    gpr[5] = math.random(0, 63)
    memory.u32(tonumber(gpr[4]) + 0x6f8)[0], memory.u32(tonumber(gpr[4]) + 0x6fc)[0] = word(), word()
    return gpr[5] < 32 and 'low' or 'high'
end
