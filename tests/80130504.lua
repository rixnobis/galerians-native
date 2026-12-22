math.randomseed(83)
return function(case, gpr, memory)
    if case > 100 then return end
    local number = math.random(-1, 7)
    gpr[4] = number % 0x10000 + math.random(0, 0xffff) * 0x10000
    for i = -12, 95 do memory.u16(0x801bfbe8)[i] = math.random(0, 0xffff) end
    return number >= 0 and number < 7 and 'one of the seven' or 'outside'
end
