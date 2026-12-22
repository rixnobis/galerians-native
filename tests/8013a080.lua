math.randomseed(155)
return function(case, gpr, memory)
    if case > 200 then return end
    local limit = memory.u32(0x80191318)[0]
    gpr[4] = limit + math.random(-3, 2) * 4
    memory.s16(0x801c16e4)[0] = math.random(0, 10)
    return 'around the limits'
end
