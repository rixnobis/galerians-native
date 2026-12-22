math.randomseed(110)
return function(case, gpr, memory)
    if case > 100 then return end
    local records, number, sequence = 0x80010000, math.random(0, 3), math.random(0, 1)
    gpr[4] = math.random(0, 3) == 0 and 0 or records
    if gpr[4] == 0 then records = 0x801bfa30 end
    gpr[5], gpr[6] = number + math.random(0, 9) * 0x10000, math.random(0, 23) + math.random(0, 9) * 0x10000
    memory.u32(records + number * 28 + 0x10)[0] = sequence
    memory.u16(records + number * 28 + 0x14)[0] = 0
    return sequence == 1 and 'a sequence' or 'a voice'
end
