math.randomseed(710)
return function(case, gpr, memory)
    if case > 60 then return end
    local top, stack = 0x80010000, 0x80010100
    memory.u32(0x801eb560)[0], memory.u32(0x801eb544)[0] = top, stack
    for i = 0, 200 do memory.u32(top)[i] = math.random(0, 0x7fffffff) end
    memory.u16(stack)[0], memory.u16(stack)[1] = 0, math.random(1, 15)
    return 'any'
end
