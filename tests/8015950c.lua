-- Begins with a state of 801452ec.
math.randomseed(630)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor, scene, slot = 0x801c1778 + math.random(0, 3) * 6336, 0x801af308, math.random(0, 7)
    local number = math.random(0, 3)
    memory.s16(actor)[0] = number
    local record = 0x801cafc0 + number * 128 + slot * 16
    for i = 0, 2 do
        memory.s32(actor + 0x218)[i] = math.random(-1500, 1500)
        memory.s32(actor + 0x224)[i] = memory.s32(actor + 0x218)[i] + math.random(-50, 50)
        memory.s32(record)[i] = memory.s32(actor + 0x218)[i] + math.random(-1800, 1800)
    end
    local rounds = ({ math.random(0, 299), 299, math.random(300, 999), 1000 })[math.random(1, 4)]
    memory.s16(record)[7], memory.s16(record)[6] = rounds, rounds < 300 and math.random(0, 8) or math.random(0, 5)
    memory.s16(0x801c47a2)[0] = math.random(0, 3)
    memory.u32(scene + 0xae8)[0] = math.random(0, 2) == 0 and 0x400 or 0
    for i = 0, 2 do memory.u32(0x801acaac)[i] = math.random(0, 1) end
    gpr[4], gpr[5], gpr[6] = scene, actor, slot + math.random(0, 9) * 0x10000
    return rounds < 300 and 'flickers' or rounds == 1000 and 'over' or 'glows'
end
