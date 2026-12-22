-- Begins with a state of 801471f4.
math.randomseed(636)
local over = 0
return function(case, gpr, memory)
    if case > 40 then return end
    for i = 4, 6 do gpr[i] = math.random(0, 0x7fffffff) end
    -- The tasks there are have to stay: one of them is this one, and a new one would get its stack.
    memory.u16(0x801acb64)[0], over = bit.bor(memory.u16(0x801acb64)[0], math.random(0, 0x7ff)), math.random(1, 20)
    return over == 1 and 'over at once' or 'takes a while'
end, function(frame, memory)
    -- The task ends.
    if frame >= over then
        local bits, number = memory.u16(0x801acb64), memory.s16(0x801cb34a)[0]
        bits[0] = bit.band(bits[0], bit.bnot(bit.lshift(1, number)))
    end
end
