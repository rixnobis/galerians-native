math.randomseed(63)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4] = 0x80010000
    local heading = math.random(0, 0xffff)
    local target = math.random(0, 9) == 0 and heading + math.random(-2, 2) * 4096 or math.random(-0x8000, 0x7fff)
    local divisor = math.random(1, 20)
    if case > 1800 then divisor = -divisor end
    memory.u16(0x80011814)[0] = heading
    gpr[5] = divisor % 0x10000 + math.random(0, 0xffff) * 0x10000
    gpr[6] = target % 0x100000000
    return (target - heading) % 4096 == 0 and 'there already' or divisor < 0 and 'negative divisor' or 'turns'
end
