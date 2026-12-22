math.randomseed(528)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[5] = math.random(-12, 12) % 0x100000000
    for i = 0, 17 do memory.s16(0x801ae184)[i * 2], memory.s16(0x801ae184)[i * 2 + 1] = math.random(0, 9) == 0 and 320 or math.random(-10, 700), math.random(0, 240) end
    return 'anywhere'
end
