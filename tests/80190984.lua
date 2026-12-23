math.randomseed(950)
-- Begins with a state of 80185a3c.
return function(case, gpr, memory)
    if case > 60 then return end
    local stream, list, pieces = 0x801ebe28, 0x80010100, 0x80010200
    memory.u32(list)[0], memory.u32(list)[3] = case % 5 > 0 and 1 or 0, pieces
    for i = 0, 29 do memory.u32(pieces)[i] = math.random(0, 300000) end
    memory.u32(stream)[2], memory.u16(stream)[19], gpr[4] = list, math.random(0, 9), stream
    return 'any'
end
