-- Begins with a state of 801471f4.
math.randomseed(576)
return function(case, gpr, memory)
    if case > 300 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    for i = -1, 77 do memory.u32(0x801bc7a0)[i] = word() end
    memory.u32(0x801bc158)[0], memory.u32(0x80191800)[0] = word(), word()
    memory.s16(0x801bc158)[0] = math.random(-1, 13)
    return memory.s16(0x801bc158)[0] < 6 and 'none to drop' or 'some'
end
