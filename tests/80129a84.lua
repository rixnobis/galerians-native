math.randomseed(547)
return function(case, gpr, memory)
    if case > 200 then return end
    memory.u32(0x801afed8)[0] = math.random(0, 0x7fffffff)
    memory.u16(0x801aff50)[0] = math.random(0, 0xffff)
    return 'any'
end
