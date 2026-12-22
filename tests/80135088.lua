math.randomseed(171)
return function(case, gpr, memory)
    if case > 2000 then return end
    local row = math.random(0, 2)
    memory.s16(0x801c0108)[0] = row
    gpr[5], gpr[6] = math.random(0, 9), math.random(0, 7) == 0 and 1 or 0
    local first = math.random(0, 4)
    for i = 0, 2 do
        memory.s16(0x801c00f2 + i * 8)[0] = math.random(0, 8)
        memory.s16(0x801c1468 + i * 16)[0], memory.s16(0x801c1468 + i * 16)[1] = first, first + 4
    end
    memory.u16(0x801ac8e0)[0] = math.random(0, 3) == 0 and math.random(0, 0xffff) or bit.lshift(1, math.random(0, 15))
    return 'row ' .. row
end
