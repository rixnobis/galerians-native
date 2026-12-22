math.randomseed(243)
return function(case, gpr, memory)
    if case > 600 then return end
    local actor = tonumber(gpr[4])
    memory.u8(actor + 0x18)[0], memory.u8(0x801c7a80)[0] = math.random(0, 160), math.random(1, 160)
    memory.u32(0x801e258c)[0] = math.random(0, 1)
    for _, offset in ipairs { 0x218, 0x220 } do
        memory.s32(actor + offset)[0] = memory.s32(actor + offset)[0] + math.random(-300, 300)
    end
    memory.s32(actor + 0x180c)[0] = math.random(-1000000, 1000000)
    return 'any'
end
