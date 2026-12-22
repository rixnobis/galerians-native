math.randomseed(384)
return function(case, gpr, memory)
    if case > 400 then return end
    local text, items = 0x801afec0, 0x80010000
    memory.u32(text)[10] = items
    local first = math.random(0, 6)
    memory.u16(text)[8] = first
    for _, at in ipairs { 2, 12, 18 } do memory.u16(text)[at] = math.random(0, 0xffff) end
    for i = 0, 15 do
        memory.s16(items)[i * 4] = i == 15 and 0 or math.random(-1, 7)
        memory.u16(items)[i * 4 + 1] = math.random(0, 0xffff)
    end
    -- A question makes the animation of the hand, and that one goes through a sequence from the disc.
    return 'starts with ' .. memory.s16(items)[first * 4]
end
