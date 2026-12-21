math.randomseed(20)
return function(case, _, memory)
    if case > 1000 then return end
    local count = math.random(1, 20)
    local width, x = math.random(100, 300), math.random(50, 350)
    if case > 900 then x = 0x8000 + x end
    memory.s16(0x801afec6)[0] = width
    memory.u16(0x801afed0)[0] = count
    memory.u16(0x801afed2)[0] = x
    memory.u16(0x801afed4)[0] = math.random(0, 200)
    memory.s16(0x801afee0)[0] = math.random(0, count)
    memory.u32(0x801afee8)[0] = 0x80010000
    for i = 0, 99 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    return x > width and 'too long' or 'fits'
end
