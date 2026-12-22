math.randomseed(233)
return function(case, gpr, memory)
    if case > 300 then return end
    local movie = memory.u32(0x801c0018)[0]
    local ends = math.random(0, 1) == 0
    memory.u32(0x801cdea4)[0] = 0
    memory.u16(movie)[8] = ends and 456 or math.random(0, 440)
    memory.u32(0x801929d0)[0] = 320
    memory.u32(movie + 44)[0], memory.u32(movie + 48)[0] = math.random(0, 1), math.random(0, 1)
    memory.u32(0x801929c8)[0] = math.random(0, 5)
    memory.u16(0x80191f78 + memory.u32(0x801929cc)[0] * 40 + 38)[0] = math.random(100, 260)
    return ends and 'last slice' or 'slice'
end
