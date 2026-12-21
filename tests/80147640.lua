math.randomseed(30)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4] = 0x80010000
    local value = 0
    for i = 0, 31 do
        if math.random(0, 3) == 0 then value = math.random(0, 0xffff) end
        memory.u16(0x80010000)[i] = value
    end
    memory.u16(0x80010040)[0] = math.random(0, 31)
    memory.u16(0x80010042)[0] = math.random(0, 32)
    return 'runs'
end
