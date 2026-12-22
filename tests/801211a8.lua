math.randomseed(244)
return function(case, gpr, memory)
    if case > 3000 then return end
    local count = math.random(0, 5)
    local function any(range) return math.random(-range, range) end
    gpr[4], gpr[5], gpr[6], gpr[7] = any(900) % 0x100000000, any(900) % 0x100000000, 0x80010000, 0x80010008
    memory.s32(0x80010000)[0], memory.s32(0x80010008)[0] = any(900), any(900)
    memory.s32(0x801adb64)[0], memory.u32(0x801adb60)[0] = count, 0x80010010
    memory.s32(0x80191264)[0] = 5000
    for i = 0, 5 do
        local shape, data = 0x80010010 + i * 12, memory.s32(0x80010100 + i * 32)
        memory.s32(shape)[0], memory.u32(shape)[1] = math.random(0, 9) == 0 and math.random(-2, 6) or math.random(0, 3), 0x80010100 + i * 32
        for j = 0, 7 do data[j] = any(800) end
        if memory.s32(shape)[0] == 0 then
            data[0], data[1], data[2], data[3] = -1000, -1000, 2000 - math.random(0, 600), 2000 - math.random(0, 600)
        elseif memory.s32(shape)[0] == 1 then
            data[2], data[3] = math.random(50, 700), math.random(50, 700)
        elseif memory.s32(shape)[0] == 3 then
            data[2] = math.random(50, 500)
        end
        data[4] = math.random(0, 15)
    end
    return count .. ' shapes'
end
