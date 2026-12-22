-- Begins with a state of 801471f4.
math.randomseed(554)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x80010000
    memory.u32(0x801adb60)[0], memory.u32(0x801adb60)[1] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    return 'any'
end
