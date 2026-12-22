return function(case, gpr, memory)
    if case > 20 then return end
    gpr[5] = (case - 3) % 0x100000000
    memory.u16(0x801af1f0)[0], memory.u32(0x801912a0)[0] = 5, 0x55555555
    return 'zones'
end
