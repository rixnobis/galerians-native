math.randomseed(298)
local kinds = { 0, 0, 1, 2, 5, 6, 7, 8, 9, 14, 19, 22, 23, 24, 25, 26, 27, 28, 33, 34, 35, 36, 37, 38 }
return function(case, gpr, memory)
    if case > 1500 then return end
    local actor = tonumber(gpr[4])
    local function any(range) return math.random(-range, range) end
    local kind = kinds[math.random(1, #kinds)]
    memory.s16(actor + 4)[0] = kind
    local flags, moves = 0, math.random(0, 1) == 1
    if moves then flags = flags + 0x100 end
    if math.random(0, 3) == 0 then flags = flags + 0x200 end
    if math.random(0, 9) == 0 then flags = flags + 0x20000 end
    if math.random(0, 5) == 0 then flags = flags + 0x40000 end
    if math.random(0, 5) == 0 then flags = flags + 0x100000 end
    memory.u32(actor + 0x1858)[0] = flags
    for i = 0, 2 do
        memory.s32(actor + 0x17c8)[i] = any(900) * 4096 + math.random(0, 4095)
        memory.s32(actor + 0x17d4)[i] = any(200)
        memory.s32(actor + 0x17e0)[i] = any(200)
        memory.s32(actor + 0x218)[i] = any(900)
    end
    memory.s16(actor + 0x1814)[0] = math.random(0, 4095)
    memory.u32(actor + 0x7c)[0] = memory.u32(actor + 0x78)[0] + math.random(0, 3) * 100
    memory.u16(actor + 0x72)[0] = math.random(76, 80)
    memory.u16(actor + 0x181c)[0] = math.random(0, 2) == 0 and math.random(0, 0xffff) or 0
    memory.s16(actor + 0x139a)[0] = math.random(0, 9) == 0 and 3 or 0
    memory.s16(actor + 0x13a0)[0] = math.random(0, 9) == 0 and 3 or 0
    memory.s16(actor + 0x13a6)[0] = math.random(0, 3) == 0 and 3 or 0
    memory.s16(actor + 0x13aa)[0] = math.random(0, 1)
    local count = math.random(0, 4)
    memory.s32(0x801adb64)[0], memory.u32(0x801adb60)[0] = count, 0x80010010
    memory.s32(0x80191264)[0] = 5000
    for i = 0, 5 do
        local shape, data = 0x80010010 + i * 12, memory.s32(0x80010100 + i * 32)
        memory.s32(shape)[0], memory.u32(shape)[1] = math.random(1, 3), 0x80010100 + i * 32
        for j = 0, 7 do data[j] = any(800) end
        if memory.s32(shape)[0] == 1 then data[2], data[3] = math.random(50, 700), math.random(50, 700) end
        if memory.s32(shape)[0] == 3 then data[2] = math.random(50, 500) end
        data[4] = math.random(0, 15)
    end
    return moves and 'moves' or 'stays'
end
