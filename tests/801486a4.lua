math.randomseed(90)
return function(case, _, memory)
    if case > 2000 then return end
    for i = 0, 15 do memory.u16(0x801931fc)[i] = math.random(0, 60) end
    memory.u32(0x801912c4)[0] = math.random(0, 3) == 0 and 1 or 0
    local present = 0
    for n = 0, 3 do
        local actor, frame, attack = 0x801c1778 + n * 6336, 0x80010100 + n * 0x100, 0x80011000 + n * 0x40
        for i = 0, 15 do
            memory.s32(actor + 0x88 + i * 244 + 0xa8)[0] = math.random(-5, 5)
            memory.s32(actor + 0x88 + i * 244 + 0xb0)[0] = math.random(-5, 5)
        end
        memory.s16(actor + 4)[0] = n > 0 and math.random(0, 3) == 0 and -1 or n
        if memory.s16(actor + 4)[0] ~= -1 then present = present + 1 end
        memory.u32(actor + 0x7c)[0] = frame
        memory.u16(frame + 0x60)[0] = math.random(0, 4) == 0 and 0 or 2 ^ math.random(1, 15)
        memory.u32(actor + 0x174c)[0], memory.u32(actor + 0x1750)[0], memory.u32(actor + 0x1754)[0] = attack, 1, 2 + n
        for i = 0, 15 do memory.u16(attack)[i] = math.random(0, 0xffff) end
        memory.u16(actor + 0x1814)[0], memory.u16(actor)[0], memory.u16(actor + 0x72)[0] = math.random(0, 4095), n, math.random(0, 200)
        memory.u16(actor + 0x176c)[0] = math.random(0, 2)
        memory.u16(actor + 0x176e)[0] = math.random(0, 3)
        memory.u16(actor + 0x1770)[0] = math.random(0, 1) * math.random(1, 3)
        memory.u32(actor + 0x1858)[0] = math.random(0, 0xffff)
    end
    memory.u32(0x801cad50)[0] = math.random(0, 1)
    return present .. ' actors'
end
