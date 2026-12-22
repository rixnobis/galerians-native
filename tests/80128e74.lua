return function(case, gpr, memory)
    if case > 8 then return end
    memory.u16(0x80191340)[0] = case % 2 == 0 and 0 or case * 0x40
    return case % 2 == 0 and 'no menu' or 'a menu'
end, function(frame, memory)
    if frame == 5 then memory.u16(0x80191340)[0] = 0 end
end
