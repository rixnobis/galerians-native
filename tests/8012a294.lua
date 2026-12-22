math.randomseed(54)
return function(case, gpr, memory)
    if case > 1000 then return end
    local count, width = math.random(0, 20), math.random(100, 300)
    local x, starts = width - math.random(-2, 20), math.random(0, 3) == 0
    gpr[4] = math.random(32, 127)
    memory.s16(0x801afec6)[0] = width
    memory.u16(0x801afed0)[0] = count
    memory.u16(0x801afed2)[0] = x
    memory.u16(0x801afed4)[0] = math.random(0, 200)
    memory.u16(0x801afed6)[0] = math.random(0, 0xffff)
    memory.s16(0x801afee0)[0] = math.random(0, count)
    memory.s16(0x801afee2)[0] = starts and math.random(-1, 0) * 2 + 1 or 0
    memory.u32(0x801afee8)[0] = 0x80010000
    for i = 0, 99 do memory.u16(0x80010000)[i] = math.random(0, 0xffff) end
    return starts and 'a word starts' or 'inside a word'
end
