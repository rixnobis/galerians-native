math.randomseed(32)
local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
return function(case, gpr, memory)
    if case > 500 then return end
    local count = math.random(-1, 20)
    gpr[4], gpr[5] = word(), 0x80010000
    gpr[6], gpr[7] = math.random(-2, 20) % 0x100000000, count % 0x100000000
    memory.u32(0x801eb578)[0] = 0x80011000
    memory.u32(0x80011070)[0] = 0x80012000
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    memory.u16(0x80192a18)[0] = math.random(0, 0xffff)
    memory.u16(0x801c00f4)[0] = math.random(0, 0xffff)
    memory.u16(0x801c00f6)[0] = math.random(0, 0xffff)
    memory.s16(0x801c00e4)[0] = math.random(-0x8000, 0x7fff)
    memory.s16(0x801c0108)[0] = math.random(0, 1)
    for i = 0, 319 do memory.u32(0x80010000)[i] = word() end
    for i = 0, 15 do memory.u32(0x80012000)[i] = word() end
    return count > 0 and 'some' or 'none'
end
