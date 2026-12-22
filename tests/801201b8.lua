math.randomseed(382)
-- How far the fade is, and what is zero when the file is there.
local FADE, LOADING = 0x801acc42, 0x801acbb8
return function(case, gpr, memory)
    if case > 60 then return end
    local door = ({ 90, 91, 99, 95, 96, math.random(0, 11) })[case % 6 + 1]
    local scene = tonumber(gpr[4])
    memory.u32(LOADING)[0] = 0
    gpr[5], gpr[6], gpr[7] = math.random(0, 3), math.random(0, 0xffff), door
    memory.u16(scene + 4)[0] = math.random(0, 3)
    memory.u32(scene + 0xae8)[0] = math.random(0, 0xffff)
    memory.u16(FADE)[0] = math.random(1, 255)
    return door < 90 and 'a door' or 'door ' .. door
end, function(frame, memory)
    if frame == 4 then memory.u16(FADE)[0] = 0 end
    if frame == 9 then memory.u32(LOADING)[0] = 0 end
end, { withoutArguments = true }
