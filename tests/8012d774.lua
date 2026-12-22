math.randomseed(320)
return function(case, gpr, memory)
    if case > 1000 then return end
    local actor, frames = tonumber(gpr[4]), 0x80010000
    for i = 0, 499 do memory.u16(frames)[i] = math.random(0, 0xffff) end
    local count = math.random(2, 10)
    for i = 0, 9 do memory.u16(frames + i * 100 + 98)[0] = math.random(0, 0xfff) + (i >= count - 1 and 0x8000 + math.random(0, 1) * 0x1000 or 0) end
    memory.u32(actor + 0x78)[0] = frames
    memory.u32(actor + 0x7c)[0] = frames + math.random(0, count - 1) * 100
    memory.u16(actor + 0x76)[0], memory.u16(actor + 0x74)[0] = math.random(0, 99), math.random(0, 400)
    memory.u32(actor + 0x1858)[0] = 0x100000 + math.random(0, 0xfff) + (math.random(0, 9) == 0 and 0x20000 or 0)
    for part = 0, 15 do
        for k = 0, 2 do memory.s16(actor + 0x15c + part * 244)[k] = math.random(-2048, 2047) end
    end
    local blending = math.random(0, 1) == 1
    memory.s16(actor + 0x17b8)[0], memory.s16(actor + 0x17b8)[1] = blending and math.random(1, 10) or 0, blending and 10 or 0
    return blending and 'going over' or 'not going over'
end
