math.randomseed(121)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = 0x801af308
    for i = 0, 1 do
        local word = memory.u32(0x801af308 + 0x3c + i * 4)
        word[0] = bit.bor(bit.band(word[0], bit.bnot(4)), math.random(0, 1) * 4)
    end
    return 'both bits'
end
