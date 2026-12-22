-- Begins with a state of 801471f4.
math.randomseed(618)
return function(case, gpr, memory)
    if case > 200 then return end
    local which = math.random(0, 9)
    gpr[4] = which + math.random(0, 9) * 0x10000
    for i = 0, 2 do memory.u32(0x801c7ac0 + which * 2584 + 0x9cc)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    gpr[5], gpr[6], gpr[7] = 0x80010000, 0x80010002, 0x80010004
    return 'any'
end
