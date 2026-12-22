math.randomseed(46)
return function(case, gpr, memory)
    if case > 3000 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80010010
    for _, address in ipairs { 0x80010000, 0x80010010 } do
        for i = 0, 3 do
            memory.u16(address)[i] = case % 2 == 0 and math.random(0, 0xffff)
                or (math.random(-4, 4) * 1024 + math.random(-1, 1)) % 0x10000
        end
    end
    local step, total = math.random(-1, 20), math.random(1, 20)
    if case > 2000 then step = math.random(-0x8000, 0x7fff) end
    if case > 2500 then
        repeat total = math.random(-0x8000, 0x7fff) until total ~= 0
    end
    if case > 2900 then total = -1 end
    -- Garbage above the 16 bits must not matter.
    gpr[6] = step % 0x10000 + math.random(0, 0xffff) * 0x10000
    gpr[7] = total % 0x10000 + math.random(0, 0xffff) * 0x10000
    local nearest = math.random(0, 1)
    memory.u32(tonumber(gpr[29]) + 16)[0] = nearest * 0x10000
    return (step > 0 and 'moves' or 'stays') .. (nearest == 1 and ', nearest form' or ', as it is')
end
