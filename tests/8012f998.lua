math.randomseed(177)
return function(case, _, memory)
    if case > 60 then return end
    memory.s16(0x80191e8a)[0] = math.random(0, 15)
    for i = 0, 14 do
        local bank = 0x801bfa30 + i * 28
        if memory.s16(bank)[1] < 0 and math.random(0, 3) == 0 then memory.s16(bank)[1] = i end
        memory.u32(bank + 0xc)[0], memory.u32(bank + 0x18)[0] = math.random(0, 100000), math.random(0, 100000)
    end
    return 'some kept'
end
