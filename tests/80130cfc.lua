math.randomseed(123)
return function(case, gpr, memory)
    if case > 300 then return end
    local x, z = memory.s32(0x801c1778 + 0x17c8)[0] / 4096, memory.s32(0x801c1778 + 0x17d0)[0] / 4096
    local stack = memory.s32(gpr[29] + 16)
    stack[0] = math.random(0, 3) == 0 and math.random(0, 23) or -1
    stack[1], stack[2] = math.floor(x) + math.random(-2000, 2000), math.floor(z) + math.random(-2000, 2000)
    stack[3] = math.random(0, 127)
    memory.u16(0x801c1778 + 0x1814)[0] = math.random(0, 4095)
    memory.s16(0x801bf7e8)[0] = math.random(15, 23)
    return 'around the player'
end
