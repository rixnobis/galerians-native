math.randomseed(406)
return function(case, gpr, memory)
    if case > 600 then return end
    local actor, slot, number = tonumber(gpr[5]), math.random(0, 7), memory.s16(tonumber(gpr[5]))[0]
    gpr[6] = slot
    local record = 0x801cad60 + number * 128 + slot * 16
    for i = 0, 2 do memory.s32(record)[i] = memory.s32(actor + 0x218)[i] + math.random(-900, 900) end
    local time = ({ 0, 100, 299, 300, 301, 999, 1000 })[math.random(1, 7)]
    memory.s16(record)[6], memory.s16(record)[7] = math.random(0, 8), time
    local burning = math.random(0, 3)
    memory.s16(0x801caf60 + number * 16)[slot] = burning
    memory.s16(0x801c1778 + burning * 6336 + 0x1786)[0] = math.random(-1, 2)
    memory.u32(tonumber(gpr[4]) + 0xae8)[0] = math.random(0, 1) * 0x400
    return 'time ' .. time
end
