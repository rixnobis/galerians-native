math.randomseed(38)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4] = 0x80010000
    for i = -2, 25 do memory.u32(0x80010698)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    local number = case <= 1500 and math.random(0, 191) or math.random(-300, 400)
    gpr[5], gpr[6] = number % 0x100000000, math.random(-1, 3) % 0x100000000
    return number >= 0 and number < 192 and 'in range' or 'out of range'
end
