math.randomseed(789)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u32(0x801acb68)[0], memory.u32(0x801eb6c8)[0] = case % 6 == 0 and 1 or 0, case % 5
    memory.u32(0x801acb80)[0] = 1
    for i = 0, 3 do memory.u32(0x801eb6d8)[i] = math.random(0, 9) end
    return 'state ' .. case % 5
end
