math.randomseed(221)
return function(case, gpr, memory)
    if case > 400 then return end
    local part, top = 0x80010000, memory.u32(0x801eb560)[0]
    gpr[5] = part
    for i = 0, 8 do memory.s16(top)[i] = math.random(-4096, 4096) end
    for i = 5, 7 do memory.s32(top)[i] = math.random(-5000, 5000) end
    for i = 0, 2 do
        memory.s32(part + 0xc8)[i] = math.random(-3000, 3000)
        memory.s16(part + 0xc0)[i] = math.random(-4096, 4096)
        memory.s16(part + 0xb8)[i] = math.random(0, 5) == 0 and math.random(-32768, 32767) or math.random(-400, 400)
    end
    return 'any'
end
