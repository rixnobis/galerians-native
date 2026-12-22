math.randomseed(77)
return function(case, gpr, memory)
    if case > 3000 then return end
    local oneWay = math.random(0, 3) == 0 and 1 or 0
    gpr[4], gpr[5], gpr[6], gpr[7] = 0, 0x80012000, 0x80014000, oneWay
    for i = 0, 15 do memory.u16(0x801931fc)[i] = math.random(0, 60) end
    for n, actor in ipairs { 0x80012000, 0x80014000 } do
        local frame, attack = 0x80010000 + n * 0x100, 0x80011000 + n * 0x10
        for i = 0, 15 do
            memory.s32(actor + 0x88 + i * 244 + 0xa8)[0] = math.random(-6, 6)
            memory.s32(actor + 0x88 + i * 244 + 0xb0)[0] = math.random(-6, 6)
        end
        memory.u32(actor + 0x7c)[0] = frame
        -- Often a single part, sometimes none, sometimes a mess.
        local kind = math.random(0, 9)
        memory.u16(frame + 0x60)[0] = kind == 0 and 0 or kind == 1 and 1 or kind < 8 and 2 ^ math.random(1, 15) or math.random(0, 0xffff)
        memory.u32(actor + 0x174c)[0] = attack
        memory.u32(actor + 0x1750)[0] = 0
        memory.u16(attack)[1] = math.random(0, 0xffff)
        memory.u16(actor + 0x1814)[0], memory.u16(actor)[0], memory.u16(actor + 0x72)[0] = math.random(0, 4095), n, math.random(0, 200)
        memory.u16(actor + 0x176e)[0] = math.random(0, 1) * 2
        for i = 0, 2 do memory.u16(actor + 0x1772)[i] = math.random(0, 0xffff) end
        memory.u32(actor + 0x1858)[0] = math.random(0, 0xffff)
    end
    return oneWay == 1 and 'one way' or 'both ways'
end
