math.randomseed(283)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
local edges = { 0, 29, 30, 1799, 1800, 107999, 108000, 107999 + 108000 * 98, 108000 * 99, 108000 * 100, 108000 * 101, 0xffffffff }
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4], gpr[5] = edges[case] or (case % 2 == 0 and word() or math.random(0, 20000000)), 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = word(), word()
    return edges[case] and 'edge' or 'any'
end
