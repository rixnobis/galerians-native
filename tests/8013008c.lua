math.randomseed(182)
return function(case, gpr, memory)
    if case > 60 then return end
    memory.s16(0x801bfc90)[0] = math.random(0, 9) == 0 and 15 or math.random(0, 6)
    gpr[7] = math.random(0, 127)
    local stack = memory.s32(gpr[29] + 16)
    stack[0], stack[1], stack[2], stack[3] = math.random(0, 1), math.random(0, 2), math.random(0, 100), math.random(0, 100)
    return memory.s16(0x801bfc90)[0] == 15 and 'full' or 'room'
end
