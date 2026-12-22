math.randomseed(134)
return function(case, gpr, memory)
    if case > 200 then return end
    memory.s16(0x801bfc90)[0] = math.random(0, 6)
    gpr[4], gpr[5] = math.random(-1, 7) % 0x100000000, math.random(0, 0xffff)
    return 'around the count'
end
