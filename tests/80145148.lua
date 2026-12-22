math.randomseed(407)
return function(case, gpr, memory)
    if case > 40 then return end
    gpr[4], gpr[5], gpr[6] = 0x80010000, math.random(0, 3) == 0 and 0 or 0x80010100, math.random(0, 3) == 0 and 0 or 0x80010200
    for i = 0, 255 do memory.u32(0x80010000)[i] = math.random(0, 0x7fffffff) end
    return (gpr[5] == 0 and 'no' or 'a') .. ' first, ' .. (gpr[6] == 0 and 'no' or 'a') .. ' second'
end
