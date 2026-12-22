math.randomseed(542)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = math.random(0, 3) + math.random(0, 1) * 0x10000
    for i = 0, 19 do memory.u16(0x801939c0)[i] = math.random(0, 0xffff) end
    for i = 0, 119 do memory.u32(0x801cc130)[i] = math.random(0, 0x7fffffff) end
    return 'disc ' .. gpr[4] % 0x10000
end
