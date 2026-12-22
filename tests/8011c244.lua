return function(case, gpr, memory)
    -- Not with anything else in the word: what is called then never returns.
    if case > 1 then return end
    memory.u32(0x801acbb8)[0] = 0
    return "any"
end
