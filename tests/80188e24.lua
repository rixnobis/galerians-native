math.randomseed(797)
return function(case, gpr, memory)
    if case > 150 then return end
    local data, at, far = 0x80010000, 0x80010000, ({ 60, 500, 3000, 32767 })[case % 4 + 1]
    for kind = 0, 3 do
        local corners = kind % 2 == 0 and 4 or 3
        memory.u16(at)[0] = math.random(0, 4)
        local count = memory.u16(at)[0]
        at = at + 2
        for _ = 1, count do
            for i = 0, corners * 3 - 1 do memory.s16(at)[i] = math.random(-far, far) end
            at = at + corners * 6
            for i = 0, corners - 1 do memory.u16(at)[i] = math.random(0, 0xffff) end
            at = at + corners * 2
            if kind > 1 then
                for i = 0, corners * 3 - 1 do memory.s16(at)[i] = math.random(-4096, 4096) end
                at = at + corners * 6
            end
        end
    end
    gpr[4], gpr[5], gpr[6], gpr[7] = data, 0x80012000, 0x80011000, math.random(0, 2)
    return 'as large as ' .. far
end
