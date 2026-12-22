math.randomseed(522)
local LOADING, TASKS = 0x801acbb8, 0x801912fc
return function(case, gpr, memory)
    if case > 300 then return end
    local scene, how = tonumber(gpr[4]), math.random(-1, 5)
    memory.u32(LOADING)[0], memory.u32(TASKS)[0] = 0, 1
    gpr[5] = how % 0x10000
    memory.u16(scene + 0x668)[0] = case % 50 == 0 and 1 or math.random(0, 1) * 2
    for i = 0, 1 do memory.u32(scene + 0x6f8)[i] = math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    return 'how ' .. how
end, function(frame, memory, readFile)
    if memory.u32(LOADING)[0] ~= 0 then
        readFile()
        memory.u32(LOADING)[0] = 0
        -- Another file can be read now.
        memory.u32(0x801e2288)[0] = bit.band(memory.u32(0x801e2288)[0], bit.bnot(16))
    end
end
