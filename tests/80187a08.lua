math.randomseed(776)
local function matrix(memory, where, far)
    local at = tonumber(memory.u32(where)[0])
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    memory.u16(at)[9] = math.random(0, 0xffff)
    for i = 5, 7 do memory.s32(at)[i] = math.random(-far, far) end
    return at
end
return function(case, gpr, memory)
    if case > 150 then return end
    local far = case % 3 == 0 and 0x7fffffff or 5000
    matrix(memory, 0x801eb560, far)
    matrix(memory, 0x801eb56c, far)
    gpr[4] = 0x80010000
    for i = 0, 2 do memory.s16(0x80010000)[i] = math.random(-8192, 8192) end
    return 'any'
end
