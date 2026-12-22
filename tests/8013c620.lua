math.randomseed(513)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor, which = tonumber(gpr[4]), math.random(0, 1) == 0 and 4 or math.random(5, 9)
    local part, width = actor + 136 + which * 244, actor + (which == 4 and 0x139c or 0x13a2)
    gpr[5] = which + math.random(0, 1) * 0x10000
    for i = 0, 2 do
        memory.s32(part + 0xa8)[i], memory.s32(part + 0xdc)[i] = math.random(-3000, 3000), math.random(-60, 60)
        memory.u16(part + 0xec)[i] = math.random(0, 0xffff)
    end
    memory.s32(part + 0xac)[0] = math.random(-40, 80)
    memory.s16(width)[0], memory.s16(width)[1] = math.random(0, 400), math.random(0, 1) == 0 and math.random(-2, 3) or math.random(0, 90)
    return memory.s32(part + 0xac)[0] > 0 and 'flies' or 'lies'
end
