math.randomseed(224)
return function(case, gpr, memory)
    if case > 400 then return end
    local actor, scene = gpr[5], gpr[4]
    for i = 0, 3 do memory.u16(actor + 0x175c)[i] = math.random(0, 3) end
    for i = 0, 2 do memory.u32(actor + 0x17ec)[i] = math.random(0, 5000) end
    if math.random(0, 1) == 0 then memory.u32(scene + 0xae8)[0] = bit.bxor(memory.u32(scene + 0xae8)[0], 0x400) end
    -- A short one that looks at its first argument, for the handler.
    local handler = math.random(0, 2)
    memory.u32(actor + 0x187c)[0] = handler == 0 and 0 or 0x80126200
    return handler == 0 and 'no handler' or 'handler'
end
