-- Begins with a state of 8014e760.
math.randomseed(661)
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4] = 0x80010000
    memory.s16(0x80010000)[0], memory.u16(0x801adc82)[0] = case % 10 == 0 and math.random(-32768, 32767) or math.random(0, 255), math.random(1, 255)
    return case % 10 == 0 and 'anything' or 'a shade'
end, function(frame, memory)
    -- It can be another one in the end.
    if frame == 25 then memory.s16(0x80010000)[0] = memory.s16(0x80010000)[0] / 2 end
end
