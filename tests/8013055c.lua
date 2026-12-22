math.randomseed(531)
return function(case, gpr, memory)
    if case > 500 then return end
    memory.s16(0x801bfc90)[0] = math.random(-1, 7)
    for i = 0, 6 do
        local record = memory.s16(0x801bfbe8 + i * 24)
        record[4], record[9] = math.random(-1, 1), math.random(0, 3) == 0 and math.random(1, 0x7fff) or -math.random(0, 5)
    end
    return 'any'
end
