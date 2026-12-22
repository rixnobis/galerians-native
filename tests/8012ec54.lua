math.randomseed(126)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = math.random(0, 9) == 0 and math.random(-200, 0) % 0x100000000 or math.random(0, 160)
    memory.s16(0x801afdf6)[0] = math.random(0, 10)
    return 'volume and setting'
end
