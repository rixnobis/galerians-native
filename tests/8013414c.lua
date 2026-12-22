math.randomseed(209)
return function(case, gpr, memory)
    if case > 300 then return end
    local ring, next, movie = memory.u32(0x801cded8)[0], memory.u32(0x801cdec4), memory.u32(0x801c0018)[0]
    local wraps = math.random(0, 3) == 0
    if wraps then
        memory.u16(ring + next[0] * 32)[0] = 1
        memory.u16(ring)[0] = 2
    end
    local header = wraps and ring or ring + next[0] * 32
    if next[0] == 0 then memory.u16(ring)[0] = 2; header = ring end
    local last = math.random(1, 500)
    memory.u32(movie + 108)[0] = last
    memory.u32(header + 8)[0] = math.random(0, 3) == 0 and math.random(0, 0x7fffffff) or last + math.random(-2, 2)
    memory.u16(header + 16)[0], memory.u16(header + 18)[0] = math.random(0, 65535), math.random(0, 65535)
    memory.u32(0x801929d0)[0], memory.u32(0x801929d8)[0] = 0x55555555, math.random(0, 1)
    return wraps and 'wraps' or 'in order'
end
