math.randomseed(93)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor, there = 0x80010000, 0
    gpr[4] = actor
    memory.s16(actor)[0] = math.random(0, 3)
    for i = 0, 3 do
        local entry = actor + 0x1790 + i * 8
        memory.s16(entry)[0] = math.random(0, 3) == 0 and -1 or i
        memory.s32(entry + 4)[0] = math.random(0, 5) * 100
        if memory.s16(entry)[0] ~= -1 and i ~= memory.s16(actor)[0] then there = there + 1 end
    end
    for i = 0, 3 do memory.u16(actor + 0x17b0)[i] = 0x5555 end
    return there .. ' others'
end
