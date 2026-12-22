math.randomseed(379)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[5] = ({ 0, 1, 0x10000, 0xffff })[math.random(1, 4)]
    for i = 0, 2 do memory.u16(0x801912da)[i] = math.random(0, 0xffff) end
    memory.u16(0x801afea0)[0] = math.random(1, 0xffff)
    memory.u32(tonumber(gpr[4]) + 0xae8)[0] = math.random(0, 0xffff)
    return gpr[5] % 0x10000 == 0 and 'leaves' or 'stays'
end
