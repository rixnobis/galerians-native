math.randomseed(81)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x80010000
    local count, zone = math.random(0, 8), math.random(0, 9)
    if case > 250 then count, zone = math.random(0, 255), math.random(0, 255) end
    memory.u8(0x80010000)[0x10], memory.u8(0x80010000)[0x11] = count, zone
    memory.u32(0x80010014)[0] = 0x80011000
    return zone < count and 'there' or 'not there'
end
