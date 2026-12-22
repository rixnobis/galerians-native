math.randomseed(260)
return function(case, gpr, memory)
    if case > 400 then return end
    local thing, actor = gpr[4], 0x801c1778 + 6336
    memory.s16(thing + 0x99e)[0] = math.random(0, 5) == 0 and 3 or 0
    memory.s16(actor + 4)[0] = math.random(4, 5)
    memory.u32(actor + 0x1858)[0] = math.random(0, 1) * 0x20000
    memory.u32(thing + 0x998)[0] = math.random(10, 200)
    for i = 0, 2 do
        memory.s32(thing + 0x9cc)[i] = math.random(-9000000, 9000000)
        memory.s16(thing + 0x9f0)[i] = math.random(-6000, 6000)
        memory.s32(thing + 0xa8)[i] = math.random(-2000, 2000)
    end
    return 'any'
end
