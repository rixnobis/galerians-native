math.randomseed(275)
return function(case, gpr, memory)
    if case > 100 then return end
    gpr[4], gpr[5] = math.random(0, 65535), math.random(0, 65535)
    memory.u32(0x801c2fd0)[0] = math.random(0, 1) * 0x800000 + math.random(0, 0x7fffff)
    return 'any'
end
