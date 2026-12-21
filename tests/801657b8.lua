math.randomseed(23)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4], gpr[5] = math.random(0, 2), math.random(0, 2)
    gpr[6] = math.random(-3, 300) % 0x100000000
    local on = math.random(0, 9) > 0
    memory.s16(0x801afdf8)[0] = on and 1 or 0
    for i = 0, 3 do memory.u8(0x801ccb34)[i] = math.random(0, 255) end
    return on and 'on' or 'off'
end
