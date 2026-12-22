math.randomseed(100)
return function(case, gpr, memory)
    if case > 300 then return end
    local voice = math.random(-1, 23)
    gpr[5], gpr[6] = math.random(0, 5), voice % 0x100000000
    memory.u16(0x801bf7e8)[0] = math.random(15, 24)
    return voice < 0 and 'next voice' or 'this voice'
end
