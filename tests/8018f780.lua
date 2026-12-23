math.randomseed(730)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = case % 5 == 4 and 0xffffffff or case % 5
    for _, at in ipairs { 0x801acb80, 0x801acb68, 0x801acb7c, 0x801eb6c8 } do memory.u32(at)[0] = 7 end
    return 'any'
end
