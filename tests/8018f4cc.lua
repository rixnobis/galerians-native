math.randomseed(729)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x801eb6d8)[0], memory.u32(0x801acb68)[0] = math.random(0, 3) == 0 and 2 or 0, math.random(0, 3) == 0 and 1 or 0
    memory.u32(0x801eb6c8)[0] = math.random(0, 3)
    return 'any'
end
