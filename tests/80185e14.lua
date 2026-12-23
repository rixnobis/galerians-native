math.randomseed(704)
return function(case, gpr, memory)
    if case > 2000 then return end
    local pad, data = tonumber(gpr[5]), 0x80010000
    gpr[4] = data
    local held = math.random(0, 3) == 0 and 0 or math.random(0, 0xffff)
    memory.u8(data)[0], memory.u8(data)[1] = 255 - bit.rshift(held, 8), 255 - bit.band(held, 255)
    memory.u16(tonumber(memory.u32(pad)[0]))[0] = math.random(0, 0xffff)
    memory.u16(pad)[7] = math.random(0, 0xffff)
    memory.u8(pad)[16], memory.u8(pad)[17] = math.random(0, 3), math.random(0, 4)
    memory.u8(pad)[18], memory.u8(pad)[19] = math.random(0, 4), math.random(0, 5)
    return 'any'
end
