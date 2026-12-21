math.randomseed(33)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 500 then return end
    gpr[4], gpr[5], gpr[6], gpr[7] = word(), 0x80010000, word(), word()
    memory.u32(tonumber(gpr[29]) + 16)[0] = word()
    for i = 0, 2 do memory.u32(0x80010000)[i] = word() end
    memory.u32(0x801eb578)[0] = 0x80011000
    memory.u32(0x80011070)[0] = 0x80012000
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    for i = 0, 15 do memory.u32(0x80012000)[i] = word() end
    for i = 0, 39 do memory.u32(0x801c0fa0)[i] = word() end
    return 'random'
end
