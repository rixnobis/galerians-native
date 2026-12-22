math.randomseed(460)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.u32(0x801c15cc)[0] = 0x80010000
    local first = math.random(0, 2)
    memory.u16(0x80010000)[1] = first
    return first == 1 and 'number 1' or 'another one'
end
