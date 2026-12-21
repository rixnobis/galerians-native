-- Angles over the whole 16 bits, and around the quarter and half turns where the choice and the wrap change.
math.randomseed(3)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010010
    for _, address in ipairs { 0x80010000, 0x80010010 } do
        for i = 0, 3 do
            memory.u16(address)[i] = case <= 1000 and math.random(0, 0xffff)
                or (math.random(-4, 4) * 1024 + math.random(-1, 1)) % 0x10000
        end
    end
    return case <= 1000 and 'anywhere' or 'near quarter turns'
end
