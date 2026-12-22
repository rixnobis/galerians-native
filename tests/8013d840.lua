math.randomseed(80)
return function(case, gpr, memory)
    if case > 1000 then return end
    gpr[4], gpr[5] = 0x80012000, 0x80014000
    for _, actor in ipairs { 0x80012000, 0x80014000 } do
        memory.u16(actor)[0] = math.random(0, 3)
        for i = 0, 3 do
            memory.u16(actor + 0x1792 + i * 8)[0] = case <= 500 and math.random(0, 0xffff) or math.random(-2, 2) * 1024 % 0x10000
        end
        memory.u16(actor + 0x1814)[0] = case <= 500 and math.random(0, 0xffff) or math.random(-2, 2) * 1024 % 0x10000
    end
    return case <= 500 and 'anywhere' or 'quarter turns'
end
