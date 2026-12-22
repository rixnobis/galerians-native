-- Begins with a state of 801471f4.
math.randomseed(656)
return function(case, gpr, memory)
    if case > 8 then return end
    memory.u32(0x801912fc)[0] = 0
    memory.u32(0x80193df8)[0], memory.u32(0x80193e08)[0] = case % 4 > 0 and 1 or 0, case % 4 == 1 and 1 or 0
    -- What there is without reading: a list from before.
    if case % 4 < 2 and case > 4 then memory.u32(tonumber(memory.u32(0x80191318)[0]))[0] = 0 end
    return case % 4 == 0 and 'no sound from the disc' or case % 4 == 1 and 'without a disc' or 'asks'
end, nil, { drive = true }
