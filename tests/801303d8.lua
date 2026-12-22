math.randomseed(105)
return function(case, gpr, memory)
    if case > 100 then return end
    local value = math.random(-3, 20)
    gpr[4] = value % 0x100000000
    for i = 0, 83 do memory.u16(0x801bfbe8)[i] = math.random(0, 0xffff) end
    return value < 0 and 'negative' or 'a value'
end
