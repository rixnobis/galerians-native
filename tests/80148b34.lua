math.randomseed(13)
return function(case, gpr, memory)
    if case > 400 then return end
    gpr[4] = 0x80010000
    memory.u32(0x8001007c)[0] = 0x80012000
    local marker = ({ 0, 1, 2, 0x8000, 0xffff })[math.random(1, 5)]
    memory.u16(0x80012060)[0] = marker
    memory.u32(0x8001174c)[0] = math.random(0, 0xffff)
    memory.u32(0x80011858)[0] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff)
    return marker > 1 and 'on' or 'off'
end
