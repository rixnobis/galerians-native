math.randomseed(724)
return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(0x801eb6c8)[0] = case % 5
    for i = 0, 3 do memory.u32(0x801eb6d8)[i] = math.random(0, 100) end
    return 'any'
end
