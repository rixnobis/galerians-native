math.randomseed(300)
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor = tonumber(gpr[4])
    local function any(range) return math.random(-range, range) end
    memory.s32(actor + 0x218)[0], memory.s32(actor + 0x220)[0] = any(900), any(900)
    memory.s32(actor + 0x17c8)[0], memory.s32(actor + 0x17d0)[0] = any(900) * 4096 + math.random(0, 4095), any(900) * 4096 + math.random(0, 4095)
    memory.u32(actor + 0x7c)[0] = 0x80011000
    memory.u16(0x80011062)[0] = math.random(0, 3) * 0x4000
    memory.u32(actor + 0x1858)[0] = math.random(0, 1) + (math.random(0, 3) == 0 and 0x100000 or 0)
    memory.s16(actor + 0x1814)[0] = math.random(0, 4095)
    gpr[5] = 0x80010000
    memory.u16(0x80010062)[0] = math.random(0, 3) == 0 and 0x400 or 0
    for i = 0, 3 do memory.s16(0x80010000)[i] = any(300) end
    memory.u32(actor + 0x1858)[0] = math.random(0, 0xfff) + (math.random(0, 3) == 0 and 0x100000 or 0)
    memory.s16(actor + 0x1816)[0] = any(3000)
    local count = math.random(0, 4)
    memory.s32(0x801adb64)[0], memory.u32(0x801adb60)[0] = count, 0x80010100
    memory.s32(0x80191264)[0] = 5000
    for i = 0, 5 do
        local shape, data = 0x80010100 + i * 12, memory.s32(0x80010200 + i * 32)
        memory.s32(shape)[0], memory.u32(shape)[1] = math.random(1, 3), 0x80010200 + i * 32
        for j = 0, 7 do data[j] = any(800) end
        if memory.s32(shape)[0] == 1 then data[2], data[3] = math.random(50, 700), math.random(50, 700) end
        if memory.s32(shape)[0] == 3 then data[2] = math.random(50, 500) end
        data[4] = math.random(0, 15)
    end
    return 'any'
end
