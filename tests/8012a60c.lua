math.randomseed(62)
return function(case, _, memory)
    if case > 500 then return end
    local count, start = math.random(0, 20), math.random(0, 3) == 0 and math.random(-1, 5) or 0
    memory.u16(0x801afec0)[0], memory.u16(0x801afec0)[1] = math.random(0, 40), math.random(150, 200)
    memory.u16(0x801afed0)[0] = count
    memory.u16(0x801afedc)[0] = math.random(0, 0xffff)
    memory.s16(0x801afee4)[0] = start
    memory.u32(0x801afee8)[0] = 0x80010000
    for i = 0, 21 do
        local item = memory.u16(0x80010000 + i * 8)
        item[0] = case % 10 == 0 and math.random(0, 0xffff) or math.random(28, 127)
        item[1], item[2], item[3] = math.random(0, 7), math.random(0, 300), math.random(0, 30)
    end
    memory.u32(0x801aff5c)[0] = 0x80012800
    return start == 0 and 'from the start' or 'from another item'
end
