math.randomseed(395)
return function(case, gpr, memory)
    if case > 20 then return end
    local first = math.random(4, 14)
    memory.s16(0x801bfbd4)[0] = first
    memory.s16(0x801bfa30 + first * 28)[0] = -1
    memory.s32(0x801bf7e4)[0] = math.random(4, 14)
    return 'no such bank'
end
