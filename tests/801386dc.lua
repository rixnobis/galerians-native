math.randomseed(466)
return function(case, gpr, memory)
    if case > 6 then return end
    gpr[4] = 0x80010000
    for i = 0, 255 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    for i = 0, 63 do memory.u32(0x801c14a0)[i] = math.random(0, 0x7fffffff) end
    return 'anything there'
end
