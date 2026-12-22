math.randomseed(236)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor, place, colour = gpr[4], 0x80010000, 0x80010020
    gpr[5], gpr[6], gpr[7] = place, colour, math.random(1, 4000)
    for i = 0, 2 do
        memory.s32(actor + 0x218)[i] = math.random(-1500, 1500)
        memory.s32(actor + 0x224)[i] = memory.s32(actor + 0x218)[i] + math.random(-50, 50)
        memory.s32(place)[i] = memory.s32(actor + 0x218)[i] + math.random(-900, 900)
        memory.u8(colour)[i] = math.random(0, 3) == 0 and 0 or math.random(0, 255)
        for k = 0, 2 do
            memory.s16(memory.u32(0x801eb55c)[0] + i * 6)[k] = math.random(-4096, 4096)
            memory.s16(memory.u32(0x801eb554)[0] + i * 6)[k] = math.random(0, 4080)
        end
    end
    local full = math.random(0, 1) == 0
    for i = 0, 2 do memory.u32(0x801acaac)[i] = (full or math.random(0, 1) == 0) and 1 or 0 end
    memory.u32(0x801afdf0)[0] = math.random(0, 14) == 0 and 0x80 or 0
    return full and 'all on' or 'any'
end
