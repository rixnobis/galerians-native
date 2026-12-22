math.randomseed(232)
return function(case, gpr, memory)
    if case > 6 then return end
    memory.u32(memory.u32(0x801c0018)[0] + 40)[0] = case % 2
    -- The frame is there.
    memory.u16(memory.u32(0x801cded8)[0] + memory.u32(0x801cdec4)[0] * 32)[0] = 2
    return 'any'
end
