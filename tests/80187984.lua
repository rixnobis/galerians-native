math.randomseed(775)
local function matrix(memory, where, far)
    local at = tonumber(memory.u32(where)[0])
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    memory.u16(at)[9] = math.random(0, 0xffff)
    for i = 5, 7 do memory.s32(at)[i] = math.random(-far, far) end
    return at
end
return function(case, gpr, memory)
    if case > 100 then return end
    matrix(memory, 0x801eb560, 5000)
    local far = case % 4 == 0 and 0x7fffffff or 500
    for i = 4, 6 do gpr[i] = math.random(-far, far) end
    return 'any'
end
