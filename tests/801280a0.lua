return function(case, gpr, memory)
    if case > 1000 then return end
    local number = (case - 1) % 200 - 4
    gpr[4], gpr[5] = 0x80010000, number % 0x100000000
    memory.s32(0x80010000)[0] = math.floor((case - 1) / 200)
    for i = 0, 63 do memory.u32(0x80010698)[i] = 0xffffffff end
    return number < 64 and 'first' or number < 128 and 'second' or 'third'
end
