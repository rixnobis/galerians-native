math.randomseed(263)
return function(case, gpr, memory)
    if case > 1500 then return end
    local lights, thing = 0x801c1778 + 0x1c, gpr[4]
    local place = {}
    for i = 0, 2 do
        memory.s32(thing + 0x9cc)[i] = math.random(-9000000, 9000000)
        place[i] = math.floor(memory.s32(thing + 0x9cc)[i] / 4096)
    end
    for i = 0, 2 do
        for k = 0, 2 do
            memory.s32(lights + i * 16)[k] = math.random(0, 9) == 0 and place[k] or math.random(-2500, 2500)
            memory.u8(lights + 0x30 + i * 4)[k] = math.random(0, 3) == 0 and 0 or math.random(0, 255)
        end
        memory.s16(lights + 0x3c)[i] = math.random(0, 6000)
        memory.u8(lights + 0x42)[i] = ({ 0, 16, math.random(0, 15), math.random(0, 255) })[math.random(1, 4)]
    end
    memory.u32(0x801afdf0)[0] = math.random(0, 9) == 0 and 0x80 or 0x40
    memory.u16(0x801e2282)[0] = math.random(0, 65535)
    return 'any'
end
