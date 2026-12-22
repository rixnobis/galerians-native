math.randomseed(41)
return function(case, gpr, memory)
    if case > 2000 then return end
    local blocked = math.random(0, 19) == 0
    gpr[4], gpr[5] = 0x80010000, math.random(1, 9)
    gpr[6] = ({ 0, 1, 0x10000, 0xffffffff })[math.random(1, 4)]
    memory.u32(0x80011858)[0] = blocked and 0x8000 or 0x7fff
    local crowded = math.random(0, 3)
    for i = 0, 7 do
        memory.u32(0x80011880 + i * 8)[0] = math.random(1, 9)
        memory.s16(0x80011884 + i * 8)[0] = math.random(0, 3) <= crowded and i or -1
    end
    return blocked and 'blocked' or gpr[6] % 0x10000 == 0 and 'any slot' or 'once'
end
