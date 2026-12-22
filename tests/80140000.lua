math.randomseed(208)
return function(case, gpr, memory)
    if case > 1500 then return end
    memory.s16(0x801afdf4)[0] = math.random(0, 6)
    memory.u16(gpr[4] + 0x181e)[0] = math.random(0, 2) == 0 and math.random(0, 65535) or math.random(0, 3) == 0 and 0 or 2 ^ math.random(0, 15)
    memory.s16(gpr[4] + 0x175c)[0] = math.random(0, 5) == 0 and math.random(-32768, 32767) or math.random(-1, 4)
    return 'any'
end
