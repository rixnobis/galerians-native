-- Begins with a state of 801471f4.
math.randomseed(614)
return function(case, gpr, memory)
    if case > 300 then return end
    local from, part, scene = 0x801c1778 + math.random(0, 3) * 6336, math.random(0, 18), 0x801af308
    local place = memory.s32(from + 0x124 + part * 244)
    for k = 0, 2 do place[k] = math.random(-2000, 2000) end
    for i = 0, 3 do
        local actor = 0x801c1778 + i * 6336
        memory.s16(actor + 4)[0], memory.u32(actor + 0x1858)[0] = math.random(-1, 2), math.random(0, 0x7fffffff)
        for k = 0, 2 do
            memory.s32(actor + 0x218)[k] = math.random(-2000, 2000)
            memory.s32(actor + 0x224)[k] = case % 6 == 0 and place[k] or place[k] + math.random(-1500, 1500)
        end
    end
    memory.u32(scene + 0xae8)[0] = math.random(0, 4) == 0 and 0x80 or 0
    gpr[4], gpr[5], gpr[6] = from, part + math.random(0, 9) * 0x10000, math.random(1, 2500)
    return memory.u32(scene + 0xae8)[0] > 0 and 'not now' or case % 6 == 0 and 'at the place' or 'around it'
end
