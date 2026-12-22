math.randomseed(489)
local record, over = 0x801bfbe8, 0
return function(case, gpr, memory)
    if case > 200 then return end
    -- Four sequences that aren't being played, for the library to find.
    for i = 0, 3 do memory.u32(0x801ccbf8)[i] = 0x80010000 + i * 0x200 end
    for i = 0, 511 do memory.u32(0x80010000)[i] = 0 end
    for i = 0, 3 do memory.u32(0x80010000 + i * 0x200)[22] = math.random(1, 0x7fffffff) end
    for i = 0, 3 do
        memory.u32(0x801bfa30 + i * 28)[4] = math.random(0, 1) * 0x80012000
        memory.s16(0x801bfa30 + i * 28)[10] = i
    end
    local number, kind = math.random(0, 6), math.random(0, 1)
    gpr[4] = number + math.random(0, 9) * 0x10000
    record, over = 0x801bfbe8 + number * 24, math.random(1, 25)
    memory.u32(record)[0] = 0x801bfa30
    local fields = memory.s16(record)
    fields[2], fields[4], fields[5], fields[6] = math.random(0, 3), math.random(1, 23), kind, math.random(-9, 9)
    fields[7], fields[8] = memory.s32(0x801c1778 + 0x17c8)[0] / 4096 + math.random(-3000, 3000), memory.s32(0x801c1778 + 0x17d0)[0] / 4096 + math.random(-3000, 3000)
    fields[9], fields[10] = math.random(0, 127), math.random(0, 127)
    return kind == 0 and 'everywhere' or 'at a place'
end, function(frame, memory)
    if frame == 1 and over == 0 then over = 20 end
    if frame == 9 then memory.s16(record)[10] = 64 end
    -- Neither of the two.
    if frame == 6 and over % 4 == 0 then memory.s16(record)[5] = 2 end
    if frame >= over then memory.s16(record)[4] = 0 end
end
