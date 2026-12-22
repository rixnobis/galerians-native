math.randomseed(130)
return function(case, gpr, memory)
    if case > 600 then return end
    local setup = case % 3 == 0
    gpr[4], gpr[5] = math.random(-20, 200) % 0x100000000, math.random(-20, 200) % 0x100000000
    gpr[6] = (setup and math.random(1, 120) or math.random(-2, 0)) % 0x100000000
    memory.s16(0x801acbce)[0], memory.s16(0x801acbcc)[0] = math.random(-20, 200), math.random(-20, 200)
    memory.s16(0x801acbca)[0], memory.s16(0x801acbc8)[0] = math.random(0, 99), math.random(-200, 1000)
    return setup and 'set up' or 'step'
end
