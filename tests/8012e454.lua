-- Begins with a state of 801471f4.
math.randomseed(184)
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u16(0x8019182c)[0] = math.random(0, 9)
    -- In that state all of it has been made ready long ago.
    for i = 0, 2999 do memory.u32(0x801bc8e0)[i] = math.random(0, 0x7fffffff) end
    return 'not ready'
end, nil, { drive = true }
