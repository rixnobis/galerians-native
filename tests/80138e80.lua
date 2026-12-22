math.randomseed(459)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4], gpr[5] = math.random(0, 500), math.random(0, 2)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    for i = 0, 3 do memory.s16(0x801c15c4)[i] = math.random(-400, 400) end
    return gpr[5] == 0 and 'paper' or 'a picture'
end
