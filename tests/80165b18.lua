math.randomseed(87)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4] = math.random(-2, 30) % 0x10000 + math.random(0, 0xffff) * 0x10000
    local other = math.random(0, 1)
    memory.s16(0x801912d8)[0] = -other
    memory.u32(0x801ccb30)[0] = 0
    for i = 0, 3 do memory.u16(0x80193dec)[i] = math.random(0, 0xffff) end
    return other == 1 and 'second table' or 'first table'
end
