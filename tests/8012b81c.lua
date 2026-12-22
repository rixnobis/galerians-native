math.randomseed(306)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], gpr[5], gpr[6] = math.random(0, 3), 0x80010000, 0x80010010
    memory.u32(0x80010000)[0] = word()
    return 'any'
end
