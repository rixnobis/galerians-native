math.randomseed(779)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = case % 3 == 0 and math.random(-3000, 3000) or math.random(20, 1790)
    gpr[5] = case % 5 == 0 and math.random(-0x7fffffff, 0x7fffffff) or math.random(-50, 50)
    memory.s32(0x801e2578)[1], memory.s32(0x801e2578)[2] = math.random(-8192, 8192), math.random(-8192, 8192)
    return 'any'
end
