math.randomseed(523)
return function(case, gpr, memory)
    if case > 500 then return end
    local scene, actor = tonumber(gpr[4]), tonumber(gpr[5])
    local index, level = math.random(0, 3), math.random(0, 4)
    memory.u16(0x801e2282)[0] = math.random(0, 3) == 0 and math.random(0, 0xffff) or math.random(0, 5000) * 12
    memory.s32(scene + 0x66c)[0], memory.s32(scene + 0x670)[index] = index, math.random(-1, 4)
    memory.u16(0x801af994)[0] = level
    memory.s16(actor + 0x182e)[0] = math.random(0, 1) == 0 and level * 200 or math.random(0, 800)
    return memory.s16(actor + 0x182e)[0] == level * 200 and 'full' or 'not full'
end
