math.randomseed(441)
return function(case, gpr, memory)
    if case > 200 then return end
    local row = math.random(-1, 3)
    memory.s16(0x80191794)[0], memory.s32(0x80191798)[0] = row, math.random(0, 128)
    memory.s16(0x801aff52)[0], memory.s16(0x801aff56)[0] = math.random(0, 3), math.random(0, 1)
    memory.s16(tonumber(gpr[4]) + 0xaee)[0] = math.random(0, 10)
    gpr[5] = math.random(0, 1)
    -- Some of the pieces that may be missing, and one step less.
    for _ = 1, 3 do memory.u32(0x8019148c + math.random(0, 27) * 12)[2] = 0 end
    memory.s16(0x80191714)[math.random(0, 63)] = -1
    return 'row ' .. row
end
