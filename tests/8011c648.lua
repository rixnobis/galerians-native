math.randomseed(222)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x801929dc)[0] = math.random(0, 2)
    memory.u32(0x801e258c)[0] = memory.u32(0x801eb578)[0] == 0x801ac9b8 and 0 or 1
    for n = 0, 1 do memory.u8(0x801ac9b8 + n * 120)[109] = math.random(0, 1) end
    memory.s16(0x80190df8)[2] = 0
    return 'any'
end
