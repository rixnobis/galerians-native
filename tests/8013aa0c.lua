math.randomseed(266)
return function(case, gpr, memory)
    if case > 40 then return end
    -- Two parts, each with one 32-byte shape in the first list so 80188e24 emits a primitive
    -- whose blend byte (+7) differs between port (per-part flag) and broken (first part's flag).
    local data, blended = 0x80010000, 0x80010400
    for i = 0, 255 do memory.u32(0x80010000)[i] = 0 end
    local at = data
    for p = 0, 1 do
        memory.u16(at)[0] = math.random(0, 65535)          -- palette number
        at = at + 2
        memory.u16(at)[0] = 1                               -- one record in the first (32-byte) list
        at = at + 2
        for k = 0, 15 do memory.u16(at)[k] = math.random(0, 65535) end
        at = at + 32
        for _ = 1, 3 do memory.u16(at)[0] = 0; at = at + 2 end   -- the other three lists empty
    end
    memory.u8(blended)[0] = 0
    memory.u8(blended)[1] = 1
    gpr[5] = data
    gpr[6] = 2                                              -- two parts
    gpr[7] = math.random(0, 511)                            -- page
    memory.u32(tonumber(gpr[29]) + 16)[0] = math.random(0, 65535)   -- palette arg
    memory.u32(tonumber(gpr[29]) + 20)[0] = blended
    return 'two parts, blends differing'
end
