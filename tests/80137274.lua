math.randomseed(475)
local seed, over = 0, 4
return function(case, gpr, memory)
    if case > 60 then return end
    seed, over = case, math.random(1, 12)
    gpr[4] = 0x80010000
    memory.s16(0x80010000)[0] = 2
    memory.u32(0x801afdf0)[0] = 0
    for i = 0, 5 do memory.s16(0x801c00b0)[i] = math.random(-300, 300) end
    return 'anywhere'
end, function(frame, memory)
    memory.u32(0x801e258c)[0] = frame % 2
    math.randomseed(seed * 1000 + frame)
    memory.s16(0x80010000)[0] = ({ 1, 2, 2, 2, 200, 201 })[math.random(1, 6)]
    memory.u32(0x801afdf0)[0] = math.random(0, 6) == 0 and 0x80 or 0
    memory.s16(0x801c0f90)[0] = frame < over and 1 or 0
    for i = 0, 5 do memory.s16(0x801c00b0)[i] = math.random(-300, 300) end
end, { shared = { 296, 240 } }
