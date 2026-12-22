math.randomseed(266)
return function(case, gpr, memory)
    if case > 40 then return end
    memory.u32(tonumber(gpr[29]) + 16)[0], memory.u32(tonumber(gpr[29]) + 20)[0] = math.random(0, 65535), 0x80010000
    for i = 0, 63 do memory.u8(0x80010000)[i] = math.random(0, 1) end
    gpr[7] = math.random(0, 511)
    if case > 30 then gpr[6] = 0 end
    return case > 30 and 'no parts' or 'any page and palette'
end
