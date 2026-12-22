math.randomseed(138)
return function(case, gpr, memory)
    if case > 1500 then return end
    local step = case % 7
    memory.u32(0x801cb4b4)[0] = 0x80010000
    local width, height = math.random(1, 60), math.random(4, 200)
    memory.s16(0x80010004)[0], memory.s16(0x80010006)[0] = width, height
    local near = math.random(0, 1) == 0
    memory.s16(0x801cb498)[0] = width * 4 - (near and math.random(0, 5) or math.random(0, 200))
    memory.s16(0x801cb49a)[0] = height - math.random(0, 4)
    memory.s16(0x801cb49c)[0] = step
    memory.s16(0x801cb49e)[0] = step == 4 and math.random(0, 12) or math.random(116, 128)
    memory.s16(0x801cb4a0)[0] = math.random(-1, 2)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    return 'step ' .. step
end
