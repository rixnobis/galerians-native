math.randomseed(181)
return function(case, gpr, memory)
    if case > 60 then return end
    local data = memory.s32(gpr[6])
    data[0] = math.random(0, 40)
    for i = 0, 39 do data[1 + i * 3], data[2 + i * 3] = math.random(-1, 4), 0x55555555 end
    return 'random kinds'
end
