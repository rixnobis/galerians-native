math.randomseed(771)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.u16(0x801e22de)[0] = math.random(0, 0xffff)
    return 'any'
end
