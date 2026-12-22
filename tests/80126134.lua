math.randomseed(73)
return function(case, gpr, memory)
    if case > 100 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    gpr[4] = 0x80010000
    memory.u32(0x80010ae8)[0], memory.u32(0x8001003c)[0] = word(), word()
    memory.u16(0x801af28c)[0] = math.random(0, 20)
    for i = 0, 3 do memory.u32(0x801c1778 + i * 6336 + 0x1858)[0] = word() end
    return 'random flags'
end
