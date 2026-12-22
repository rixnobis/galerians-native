math.randomseed(136)
return function(case, gpr, memory)
    if case > 3000 then return end
    gpr[4] = 0x80010000
    local power = case % 2 == 0
    memory.u8(0x80010000)[0] = power and math.random(0, 1) * 9 or math.random(0, 27)
    memory.s16(0x80010002)[0] = math.random(0, 2) == 0 and math.random(-2, 5) * 200 or math.random(-300, 700)
    memory.u16(0x801af308 + 0x68c)[0] = math.random(0, 4)
    return power and 'kinds 0 and 9' or 'any kind'
end
