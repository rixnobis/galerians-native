math.randomseed(124)
return function(case, gpr, memory)
    if case > 200 then return end
    if case % 2 == 0 then gpr[4] = 0 end
    gpr[5] = math.random(0, 3)
    memory.s16(0x801bf7e8)[0] = math.random(15, 23)
    local stack = memory.u32(gpr[29] + 16)
    stack[1], stack[2] = math.random(0, 127), math.random(0, 1) == 0 and math.random(0, 23) or 0xffffffff
    return case % 2 == 0 and 'null' or 'given'
end
