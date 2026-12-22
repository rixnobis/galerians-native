math.randomseed(172)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x801c1778
    local level, drug = math.random(1, 3), math.random(0, 3)
    memory.u16(0x801af994)[0], memory.s32(0x801af308 + 0x66c)[0] = level, drug
    memory.s16(gpr[4] + 0x182e)[0] = math.random(0, 1) == 0 and level * 200 or math.random(0, 600)
    memory.u32(gpr[4] + 0x1858)[0] = math.random(0, 1) * 0x400
    return drug == 0 and 'no drug' or 'drug ' .. drug
end
