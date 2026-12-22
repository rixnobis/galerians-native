math.randomseed(104)
return function(case, gpr, memory)
    if case > 200 then return end
    local freezes = math.random(-1, 2)
    gpr[4], gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010f00, freezes % 0x10000 + math.random(0, 9) * 0x10000, math.random(0, 0xffff)
    for i = 0, 0x7ff do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    memory.u16(0x801acb64)[0] = case % 10 == 0 and 0xffff or math.random(0, 0xffff)
    return freezes == 1 and 'freezes' or "doesn't"
end
