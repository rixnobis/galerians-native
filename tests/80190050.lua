math.randomseed(734)
return function(case, gpr, memory)
    if case > 30 then return end
    gpr[4] = case % 5 == 0 and 5 or case % 5 == 1 and 1 or 2
    memory.u32(0x801acb2c)[0], memory.u32(0x801acb9c)[0] = 1, 9
    memory.s32(0x801acba8)[0], memory.s32(0x801acba4)[0] = math.random(-1, 1), math.random(-1, 1)
    return 'any'
end, nil, { drive = true }
