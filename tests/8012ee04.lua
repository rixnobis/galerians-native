math.randomseed(89)
return function(case, gpr, memory)
    if case > 1000 then return end
    local count = math.random(1, 10)
    local index, at = math.random(0, count - 1), 0
    gpr[4] = 0x80010000
    gpr[5], gpr[6] = index + math.random(0, 0xffff) * 0x10000, count + math.random(0, 0xffff) * 0x10000
    for i = 0, 11 do
        at = at + math.random(4, 5000)
        memory.u32(0x80010000)[i] = math.random(0, 2) == 0 and 0 or at
    end
    gpr[7] = at + 100
    return index == count - 1 and 'the last' or 'not the last'
end
