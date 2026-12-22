math.randomseed(234)
return function(case, gpr, memory)
    if case > 300 then return end
    local which = math.random(0, 12)
    gpr[4], gpr[5] = 0x55, which + math.random(0, 1) * 0x40000
    memory.s16(0x801af308 + 0x7f8)[which] = math.random(-2, 8)
    memory.u32(0x801af308 + 0x6f8)[0] = math.random(0, 7)
    return 'any'
end
