math.randomseed(774)
local function matrix(memory, where, far)
    local at = tonumber(memory.u32(where)[0])
    for i = 0, 8 do memory.s16(at)[i] = math.random(-4096, 4096) end
    memory.u16(at)[9] = math.random(0, 0xffff)
    for i = 5, 7 do memory.s32(at)[i] = math.random(-far, far) end
    return at
end
return function(case, gpr, memory)
    if case > 150 then return end
    for _, where in ipairs { 0x801eb55c, 0x801eb560, 0x801eb56c } do matrix(memory, where, 5000) end
    local colour, at = tonumber(memory.u32(0x801e2590)[0]), 0x80010100
    memory.u32(colour)[0] = math.random(0, 0x7fffffff)
    gpr[4] = 0x80010000
    for kind = 0, 3 do
        memory.u32(0x80010000)[4 + kind] = at
        local count = math.random(0, 4)
        memory.u32(at)[0] = count
        at = at + 4
        for _ = 1, count do
            for i = 0, 2 do memory.s16(at)[i] = math.random(-4096, 4096) end
            memory.u16(at)[3] = 0
            memory.u32(at)[2], memory.u32(at)[3] = 0x80011000 + math.random(0, 63) * 8, 0x80011004 + math.random(0, 63) * 8
            memory.u32(tonumber(memory.u32(at)[2]))[0] = math.random(0, 0x7fffffff)
            at = at + 16
        end
    end
    return 'any'
end
