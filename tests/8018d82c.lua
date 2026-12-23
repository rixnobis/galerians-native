math.randomseed(773)
-- Points for the lights: a normal, and where the colour goes to in each of the buffers. Then a list of addresses, and some more behind it, which the original reads as well.
local POINTS, LIST, COLOURS = 0x80010000, 0x80012000, 0x80014000
return function(case, gpr, memory)
    if case > 120 then return end
    for i = 0, 200 do
        local point = POINTS + i * 16
        for c = 0, 2 do memory.s16(point)[c] = math.random(-4096, 4096) end
        memory.u16(point)[3] = math.random(0, 0xffff)
        memory.u32(point)[2], memory.u32(point)[3] = COLOURS + i * 8, COLOURS + i * 8 + 4
    end
    for i = 0, 40 do memory.u32(LIST)[i] = POINTS + math.random(0, 40) * 64 end
    gpr[4], gpr[5], gpr[7] = case <= 12 and case or math.random(1, 30), LIST, 0x24000000 + math.random(0, 0xffffff)
    return gpr[4] % 3 == 0 and 'nothing left over' or tonumber(gpr[4] % 3) .. ' left over'
end, nil, { kept = { 6, 32 } }
