math.randomseed(55)
return function(case, gpr, memory)
    if case > 300 then return end
    gpr[4] = 0x80010000
    local zones, zone = 0x80010100, math.random(0, 9)
    memory.u8(0x80010000)[0x11] = zone
    memory.u32(0x801c7a7c)[0] = zones
    for i = 0, 12 + 72 * 10 - 1 do memory.u8(zones)[i] = math.random(0, 255) end
    for i = 0, 3 do memory.s16(0x801c1778 + i * 6336)[2] = math.random(0, 2) - 1 end
    local shade = math.random(0, 1)
    memory.s16(0x8019312e)[0] = shade * math.random(-3, -1)
    memory.s16(0x801adc82)[0] = math.random(0, 255)
    return shade == 1 and 'shade as well' or 'lights only'
end
