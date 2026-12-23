math.randomseed(777)
local function matrix(memory, where, far)
    local at = tonumber(memory.u32(where)[0])
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    memory.u16(at)[9] = math.random(0, 0xffff)
    for i = 5, 7 do memory.s32(at)[i] = math.random(-far, far) end
    return at
end
return function(case, gpr, memory)
    if case > 150 then return end
    matrix(memory, 0x801eb560, 5000)
    matrix(memory, 0x801eb56c, 5000)
    local axis = case % 4 == 0 and math.random(0, 255) or 120 + case % 4 - 1
    gpr[4], gpr[5] = math.random(-8192, 8192), axis + math.random(0, 3) * 256
    return case % 4 == 0 and 'any letter' or string.char(axis)
end
