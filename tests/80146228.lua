math.randomseed(43)
return function(case, gpr, memory)
    if case > 2000 then return end
    gpr[4], gpr[5] = 0x80010000, 0x80012000
    local which = math.random(-1, 4)
    memory.s32(0x8001066c)[0] = which
    for i = 0, 4 do memory.s32(0x80010670)[i] = math.random(-5, 200) end
    memory.s16(0x8001382e)[0] = case <= 1000 and math.random(-20, 300) or math.random(-0x8000, 0x7fff)
    return 'gauge ' .. which
end
