math.randomseed(794)
local FIRST = 0x801ebe28
return function(case, gpr, memory)
    if case > 100 then return end
    -- setStreamVolume writes its argument down instead: lui $t0, 0x8001; jr $ra; sw $a0, 0($t0).
    for i, word in ipairs { 0x3c088001, 0x03e00008, 0xad040000 } do memory.u32(0x80165764)[i - 1] = word end
    memory.u32(0x801eb6c8)[0], memory.u32(0x801acb40)[0], memory.u32(0x801acb44)[0] = math.random(0, 2), math.random(0, 999), math.random(0, 200)
    local stream, list, pieces = FIRST, 0x80010100, 0x80010200
    memory.u32(list)[0], memory.u32(list)[3] = case % 5 > 0 and 1 or 0, pieces
    for i = 0, 29 do memory.u32(pieces)[i] = math.random(0, 300000) end
    memory.u32(stream)[2], memory.u32(stream)[7] = list, math.random(0, 5000)
    memory.u16(stream)[19], memory.s16(stream)[20] = math.random(0, 9), math.random(-0x7fff, 0x7fff)
    gpr[4], gpr[5] = stream, math.random(0, 0xffff)
    return case % 5 > 0 and 'any' or 'another kind'
end
