math.randomseed(4)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4] = 0x80010000
    memory.u32(0x80010000)[0] = math.random(0, 3)
    for i = 0, 23 do memory.u32(0x80010698)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    local number = case <= 1500 and math.random(0, 191) or math.random(-300, 400)
    gpr[5] = number % 0x100000000
    return number < 0 and 'negative' or number < 64 and 'group 0' or number < 128 and 'group 1' or number < 192 and 'group 2'
        or 'past the end'
end
