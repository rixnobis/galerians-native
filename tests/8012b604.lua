-- Begins with a state of 801471f4. It never comes back, so what counts is each of the first 200 pictures it waits for, and the text on its stack, which nobody else gets to see.
return function(case, gpr, memory)
    if case > 6 then return end
    local text = memory.u8(0x801c8000)
    for i = 0, case * 30 do text[i] = 32 + (i * 7 + case) % 90 end
    text[case * 30] = 0
    gpr[4] = 0x801c8000
    return 'any text'
end, nil, { vsync = true, shared = { 264, 256 } }
