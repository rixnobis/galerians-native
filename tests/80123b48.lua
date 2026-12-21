math.randomseed(5)
return function(case, gpr, memory)
    if case > 1000 then return end
    local index, bitNumber = math.random(-3, 40), math.random(-2, 33)
    memory.u16(0x801ae1f8)[index] = math.random(0, 0xffff)
    gpr[4], gpr[5] = index % 0x100000000, bitNumber % 0x100000000
    -- 10000h is zero in the half that counts.
    gpr[6] = ({ 0, 1, 0x10000, 0xffffffff })[math.random(1, 4)]
    return (gpr[6] % 0x10000 == 0) and 'clear' or 'set'
end
