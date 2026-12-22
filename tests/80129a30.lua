-- Begins with a state of 801471f4.
math.randomseed(572)
return function(case, gpr, memory)
    if case > 400 then return end
    memory.u32(0x801afed8)[0] = math.random(0, 0x7fffffff)
    if math.random(0, 1) == 0 then memory.u32(0x801afed8)[0] = bit.bor(memory.u32(0x801afed8)[0], 10) end
    memory.s16(0x801aff50)[0] = math.random(-1, 3)
    gpr[4] = math.random(-1, 3) % 0x10000
    return gpr[4] == 0xffff and 'any answer' or 'this answer'
end
