math.randomseed(53)
return function(case, gpr, memory)
    if case > 300 then return end
    local from, out = 0x80010000 + math.random(0, 3), 0x80012000 + math.random(0, 1) * 2
    if case <= 100 then from, out = 0x80010000, 0x80012000 end
    gpr[4], gpr[5] = from, out
    local data, frames, at = memory.u8(from), math.random(1, 8), 100
    for i = 0, 99 do data[i] = math.random(0, 255) end
    for frame = 1, frames do
        for _ = 1, 48 do
            local first = math.random(0, 255)
            data[at] = first
            at = at + 1
            if first % 2 == 1 then
                data[at] = math.random(0, 255)
                at = at + 1
            end
        end
        for i = 0, 2 do data[at + i] = math.random(0, 255) end
        data[at + 3] = math.random(0, 127) + (frame == frames and 128 or 0)
        at = at + 4
    end
    for i = 0, 99 do memory.u8(0x801adbc0)[i] = math.random(0, 255) end
    memory.u32(0x8019128c)[0] = math.random(0, 1)
    return (from + out) % 4 == 0 and from % 4 == 0 and 'aligned' or 'not aligned'
end
