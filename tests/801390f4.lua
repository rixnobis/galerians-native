math.randomseed(469)
return function(case, gpr, memory)
    if case > 200 then return end
    gpr[4] = math.random(0, 500)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.u32(0x801c15cc)[0], memory.u32(0x801c15dc)[0] = 0x80010000, 0x80011000
    for i = 0, 19 do memory.u32(0x80011000)[i] = math.random(0, 0x7fffffff) end
    local first = math.random(0, 2)
    memory.u16(0x80010000)[1] = first
    memory.u16(0x801c15b0)[0], memory.s16(0x801c15c2)[0] = math.random(0, 0xffff), math.random(-200, 260)
    return first == 1 and 'number 1' or 'another one'
end
