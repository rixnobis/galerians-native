math.randomseed(88)
return function(case, gpr, memory)
    if case > 500 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    local index = math.random(-1, 15)
    for i = 4, 7 do gpr[i] = word() end
    local stack = memory.u32(tonumber(gpr[29]) + 16)
    stack[0], stack[1] = word(), index % 0x10000 + 0x30000
    for i = -6, 83 do memory.u32(0x801bc7a0)[i] = word() end
    memory.u32(0x80191800)[0] = word()
    memory.u16(0x801bc158)[0] = math.random(0, 13)
    return index < 0 and 'negative' or index >= 13 and 'too large' or index >= 5 and 'counted' or 'not counted'
end
