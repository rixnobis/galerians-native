math.randomseed(288)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[0], memory.u32(0x80010000)[1] = 0x80010010, math.random(0, 50)
    for i = 0, 15 do memory.u32(0x80010010)[i] = word() end
    return 'any'
end
