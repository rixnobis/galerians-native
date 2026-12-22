math.randomseed(518)
return function(case, gpr, memory)
    if case > 100 then return end
    for i = 0, 83 do memory.u16(0x801bfbe8)[i] = math.random(0, 0xffff) end
    gpr[4] = math.random(0, 6) + math.random(0, 1) * 0x10000
    return 'any'
end
