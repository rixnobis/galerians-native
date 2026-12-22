math.randomseed(291)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 4)
    memory.u32(tonumber(gpr[29]) + 16)[0] = 0x80010100
    memory.u32(0x80010020)[0] = 0x80010030
    for i = 0, 15 do memory.u32(0x80010030)[i] = word() end
    return 'any'
end
