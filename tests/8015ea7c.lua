math.randomseed(381)
local RUNNING = 0x801acb64
return function(case, gpr, memory)
    if case > 60 then return end
    gpr[4], gpr[5] = math.random(0, 0x7fffffff), math.random(0, 0x7fffffff)
    local full = math.random(0, 5) == 0
    memory.u16(RUNNING)[0] = full and 0xffff or math.random(0, 0x7fff) * 2 + 1
    return full and 'no free slot' or 'a free slot'
end, function(frame, memory)
    if frame == 6 then memory.u16(RUNNING)[0] = 0 end
end
