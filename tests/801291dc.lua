math.randomseed(74)
return function(case, gpr, memory)
    if case > 100 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    gpr[4] = 0x80010000
    memory.u32(0x80010ae8)[0] = word()
    memory.u16(0x801adc88)[0], memory.u16(0x80191340)[0] = math.random(0, 3), math.random(0, 3)
    for i = 0, 3 do memory.u32(0x801c1778 + i * 6336 + 0x1858)[0] = word() end
    return 'random'
end
