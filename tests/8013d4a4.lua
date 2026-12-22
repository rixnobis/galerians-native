math.randomseed(71)
return function(case, gpr, memory)
    if case > 3000 then return end
    local actor = 0x80012000
    gpr[4] = actor
    local function fixed(range) return math.random(0, 1) * math.random(-range * 4096, range * 4096) end
    local position, push, motion = memory.s32(actor + 0x17c8), memory.s32(actor + 0x17ec), memory.s32(actor + 0x17f8)
    for i = 0, 2 do
        position[i] = math.random(-4 * 4096, 4 * 4096)
        push[i] = math.random(0, 2) == 0 and fixed(2) or 0
        motion[i] = fixed(3)
    end
    memory.s32(actor + 0x180c)[0] = position[1] + math.random(-1, 1) * math.random(0, 5000)
    local count = math.random(0, 2)
    memory.s32(0x801adb64)[0], memory.u32(0x801adb60)[0] = count, 0x80010010
    memory.s32(0x80191264)[0] = 3
    for i = 0, 1 do
        memory.s32(0x80010010 + i * 12)[0], memory.u32(0x80010010 + i * 12)[1] = math.random(0, 3), 0x80010100 + i * 32
        local data = memory.s32(0x80010100 + i * 32)
        for j = 0, 7 do data[j] = math.random(-4, 4) end
    end
    local pushed = push[0] ~= 0 or push[2] ~= 0
    if pushed then return 'pushed' end
    return (motion[0] > 0 or motion[2] > 0) and 'moves' or (motion[0] < 0 or motion[2] < 0) and 'moves back' or 'still'
end
