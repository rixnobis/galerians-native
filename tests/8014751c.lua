math.randomseed(60)
return function(case, gpr, memory)
    if case > 2000 then return end
    local history, actor = 0x80010000, 0x80012000
    gpr[4], gpr[5] = history, actor
    local value = 0
    for i = 0, 31 do
        if math.random(0, 3) == 0 then value = math.random(0, 0xffff) end
        memory.u16(history)[i] = value
    end
    local count = math.random(0, 1) * math.random(0, 32)
    memory.u16(history)[32], memory.u16(history)[33] = math.random(0, 31), count
    memory.u16(0x801ac8d8)[0] = math.random(0, 0xffff)
    local control, busy = math.random(0, 3) > 0, math.random(0, 3) == 0
    memory.s16(0x801acc42)[0] = control and 255 or math.random(-1, 254)
    memory.s16(actor)[0] = busy and math.random(1, 3) or 0
    for i = 0, 2 do memory.u16(actor + 0x181c)[i] = math.random(0, 0xffff) end
    return (not control and 'no control' or busy and 'busy' or 'in control') .. (count > 0 and ', jump back' or '')
end
