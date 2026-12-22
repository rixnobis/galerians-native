math.randomseed(301)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5] = 0x80010000, math.random(0, 20)
    for i = 0, 63 do memory.u32(0x80010000)[i] = word() end
    return 'any'
end
