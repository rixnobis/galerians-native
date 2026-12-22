math.randomseed(519)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 11 do memory.u8(0x801c7a78)[i] = math.random(0, 255) end
    return 'any'
end
