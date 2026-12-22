math.randomseed(304)
return function(case, gpr, memory)
    if case > 30 then return end
    memory.s16(0x8019315a)[0] = case % 3 == 0 and 5 or math.random(0, 4)
    gpr[5] = gpr[5] % 256 + ({ 0, 5, 200, 99 })[math.random(1, 4)] * 256
    if case % 2 == 0 then memory.u32(tonumber(gpr[29]) + 16)[0] = 0 end
    return case % 3 == 0 and 'full' or 'room'
end
