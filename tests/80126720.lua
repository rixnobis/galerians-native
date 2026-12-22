-- Begins with a state of 801471f4.
math.randomseed(646)
return function(case, gpr, memory)
    if case > 20 then return end
    local scene = 0x801af308
    for i = 0x5c0 / 4, 0x868 / 4 do memory.u32(scene)[i] = math.random(0, 0x7fffffff) end
    memory.s16(scene + 0xa9c)[0] = math.random(-1, 1)
    gpr[4], gpr[5] = scene, scene + 0x48
    return memory.s16(scene + 0xa9c)[0] == 0 and 'without' or 'with it'
end
