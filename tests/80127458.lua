math.randomseed(535)
return function(case, gpr, memory)
    if case > 100 then return end
    local scene = tonumber(gpr[4])
    for i = 0x664, 0x80e, 2 do memory.u16(scene + i)[0] = math.random(0, 0xffff) end
    for i = 0, 40 do memory.u16(0x801af2b2)[i] = math.random(0, 0xffff) end
    memory.u16(0x801c1778 + 0x1824)[0] = math.random(0, 200)
    return 'any'
end
