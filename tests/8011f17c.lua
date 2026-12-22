math.randomseed(356)
return function(case, gpr, memory)
    if case > 1000 then return end
    local scene, list = tonumber(gpr[4]), memory.s16(tonumber(gpr[4]) + 0x7f8)
    local count = math.random(0, 12)
    for i = 0, 11 do list[i] = i < count and (math.random(0, 30) == 0 and 99 or math.random(0, 5)) or -1 end
    gpr[5], gpr[6] = math.random(0, 5), math.random(0, 4) == 0 and 0 or 1
    return count == 12 and 'full' or 'room'
end
