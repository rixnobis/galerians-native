math.randomseed(736)
return function(case, gpr, memory)
    if case > 20 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[5] = math.random(0, 7)
    return 'any'
end
