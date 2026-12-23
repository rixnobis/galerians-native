math.randomseed(883)
-- Begins with a state of 80185a3c.
local function matrix(memory, where, far)
    local at = tonumber(memory.u32(where)[0])
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    memory.u16(at)[9] = math.random(0, 0xffff)
    for i = 5, 7 do memory.s32(at)[i] = math.random(-far, far) end
    return at
end
return function(case, gpr, memory)
    if case > 60 then return end
    matrix(memory, 0x801eb560, 5000)
    memory.u32(0x80010000)[0] = 0x80010100
    gpr[4] = matrix(memory, 0x80010000, 5000)
    return 'any'
end
