-- What is pressed, and at which frame: the word for the pad is only written by the main loop, which most of these don't draw with.
local pressed, at
return function(case, gpr, memory)
    pressed = nil
    if case > 13 then return end
    if case > 8 then
        local kind = case - 8
        -- The two short ones, 61 and 75 frames, to their end, and others until a button is pressed.
        gpr[4], gpr[5] = ({ 6, 7, 1, 2, 8 })[kind], 0
        memory.u32(0x80193e08)[0], memory.u32(0x80190e08)[0] = 1, 0
        if kind == 3 then pressed, at = 0x800, 20 elseif kind == 4 then pressed, at = 0x40, 33 elseif kind == 5 then pressed, at = 0x100, 12 end
        if kind == 5 then memory.u16(0x801afdf4)[0] = 5 end
        return ({ 'to the end', 'to the end', 'start', 'cross', 'select' })[kind]
    end
    memory.u32(0x80193dfc)[0], memory.u32(0x80193e08)[0] = 0, case % 2
    memory.u32(0x80190e08)[0] = case % 4 == 1 and 1 or 0
    gpr[4] = case - 1
    return case % 4 == 1 and 'cut short before' or 'without the disc'
end, function(frame, memory)
    if pressed and frame == at then memory.u16(0x801ac8d8)[0] = pressed end
end, { drive = true, vsync = true }
