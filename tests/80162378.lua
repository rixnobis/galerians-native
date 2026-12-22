-- Begins with a state of 801471f4.
math.randomseed(700)
return function(case, gpr, memory)
    if case > 20 then return end
    for i = 4, 7 do gpr[i] = math.random(0, 0x7fffffff) end
    memory.u32(0x80193998)[0] = math.random(1, 0x7fffffff)
    memory.u32(0x8019399c)[0] = math.random(1, 0x7fffffff)
    memory.u32(0x801939a0)[0] = math.random(1, 0x7fffffff)
    return 'any'
end
