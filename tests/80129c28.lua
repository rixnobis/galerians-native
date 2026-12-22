math.randomseed(403)
local LOADING, TASKS = 0x801acbb8, 0x801912fc

return function(case, gpr, memory)
    if case > 20 then return end
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    memory.u32(tonumber(gpr[4]))[0] = case % 4
    memory.u32(0x80191448)[0] = case % 3 == 0 and 0x80010000 or 0
    if case % 3 > 0 then
        -- In the captured state it has the memory already. Make that block the only free one of the heap.
        local block, list = 0x8001b624, 0x801e2260
        memory.u8(block)[3] = 0
        memory.u32(block)[2], memory.u32(block)[3] = list, list
        memory.u32(list)[2], memory.u32(list)[3] = block, block
    end
    return case % 3 == 0 and 'has the memory' or 'needs memory'
end, function(frame, memory)
    if frame == 7 then memory.u32(LOADING)[0] = 0 end
end
