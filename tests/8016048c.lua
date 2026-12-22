-- Begins with a state of 801471f4.
math.randomseed(639)
return function(case, gpr, memory)
    if case > 60 then return end
    local pack, count = 0x80010000, case % 8 == 0 and 0 or math.random(1, 4)
    local at = pack + 4 + count * 8
    memory.u32(pack)[0] = count
    for i = 0, count - 1 do
        memory.u32(pack + 4)[i * 2] = at - pack
        local width, height, colours = math.random(1, 12), math.random(1, 24), math.random(1, 4)
        memory.u32(at)[0], memory.u32(at)[1], memory.u32(at)[2] = 0x10, 8, 12 + colours * 32
        memory.u16(at + 12)[0], memory.u16(at + 12)[1], memory.u16(at + 12)[2], memory.u16(at + 12)[3] = math.random(0, 40) * 16, math.random(0, 400), 16, colours
        for k = 0, colours * 16 - 1 do memory.u16(at + 20)[k] = math.random(0, 0xffff) end
        at = at + 20 + colours * 32
        memory.u32(at)[0] = 12 + width * height * 2
        memory.u16(at + 4)[0], memory.u16(at + 4)[1], memory.u16(at + 4)[2], memory.u16(at + 4)[3] = math.random(0, 900), math.random(0, 480), width, height
        at = at + 12 + width * height * 2
        if at % 4 > 0 then at = at + 2 end
    end
    gpr[4], gpr[5], gpr[6] = pack, math.random(0, 40) * 16 + math.random(0, 9) * 0x10000, math.random(480, 511)
    return count == 0 and 'none' or 'some'
end
