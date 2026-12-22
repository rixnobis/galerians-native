math.randomseed(84)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x80010000
    local negative = false
    for i = 0, 7 do
        local value = math.random(0, 9) == 0 and math.random(-3, -1) or math.random(0, 99)
        memory.s16(0x80010000)[i] = value
        negative = negative or i < 7 and value < 0
    end
    for i = 0, 95 do memory.u16(0x801bfbe8)[i] = math.random(0, 0xffff) end
    return negative and 'stops early' or 'all seven'
end
