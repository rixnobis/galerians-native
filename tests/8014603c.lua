math.randomseed(75)
return function(case, _, memory)
    if case > 100 then return end
    local function word() return math.random(0, 0xffff) * 0x10000 + math.random(0, 0xffff) end
    memory.u32(0x801af308 + 0xae8)[0] = word()
    memory.u16(0x801ae214)[0] = math.random(0, 20)
    for i = 0, 3 do
        memory.s16(0x801c1778 + i * 6336)[2] = math.random(-1, 1)
        memory.u32(0x801c1778 + i * 6336 + 0x1858)[0] = word()
    end
    return 'random flags'
end
