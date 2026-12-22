math.randomseed(128)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.s16(0x801afea8)[0] = math.random(0, 1)
    memory.s16(0x801c1498)[0] = math.random(-1, 1)
    memory.s16(0x801af28c)[0] = -1
    local flags, requests = memory.u32(0x801af308 + 0xae8), memory.u32(0x801af308 + 0x3c)
    flags[0] = bit.bxor(flags[0], math.random(0, 1) * 0x400)
    requests[0] = bit.bor(bit.band(requests[0], bit.bnot(4)), math.random(0, 3) == 0 and 4 or 0)
    memory.u16(0x80191340)[0] = 7
    return 'chosen or not'
end
