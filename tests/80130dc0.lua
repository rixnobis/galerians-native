math.randomseed(82)
return function(case, gpr, memory)
    if case > 2000 then return end
    local position, volume = math.random(-2, 130), math.random(0, 127)
    if case > 1500 then position, volume = math.random(-0x8000, 0x7fff), math.random(-0x8000, 0x7fff) end
    gpr[4], gpr[5] = position % 0x100000000, volume % 0x100000000
    if case % 2 == 0 then
        gpr[4], gpr[5] = position % 0x10000 + 0x50000, volume % 0x10000 + 0x50000
    end
    gpr[6], gpr[7] = 0x80010000, 0x80010002
    memory.u32(0x80010000)[0] = 0x55555555
    return case > 1500 and 'anything' or position <= 64 and 'left half' or 'right half'
end
