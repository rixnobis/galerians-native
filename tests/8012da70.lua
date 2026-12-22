math.randomseed(59)
return function(case, gpr, memory)
    if case > 1000 then return end
    local actor, frame = 0x80012000, 0x80010000
    gpr[4] = actor
    memory.u32(actor + 0x7c)[0] = frame
    for i = 0, 99 do memory.u16(frame)[i] = math.random(0, 0xffff) end
    local last, mirrored = math.random(0, 3) == 0, math.random(0, 1)
    memory.u16(frame + 98)[0] = math.random(0, 0x7fff) + (last and 0x8000 or 0)
    memory.u16(actor + 0x76)[0] = case <= 900 and math.random(0, 100) or math.random(0, 0xffff)
    memory.u16(actor + 0x82)[0] = math.random(0, 0xffff)
    memory.u32(actor + 0x1858)[0] = math.random(0, 0x7fff) * 2 + mirrored
    local simple = math.random(0, 5) == 0
    memory.s16(actor + 4)[0] = simple and 35 or math.random(0, 60)
    return (simple and 'kind 35' or 'any kind') .. (mirrored == 1 and ', mirrored' or '') .. (last and ', last frame' or '')
end
