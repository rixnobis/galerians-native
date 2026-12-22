math.randomseed(129)
return function(case, _, memory)
    if case > 30 then return end
    local requests = memory.u32(0x801af308 + 0x3c)
    requests[0] = bit.bor(bit.band(requests[0], bit.bnot(4)), math.random(0, 1) * 4)
    memory.s16(0x801af28c)[0] = math.random(-1, 15)
    memory.u16(0x801acb64)[0] = math.random(0, 0xffff)
    return 'allowed or not'
end
