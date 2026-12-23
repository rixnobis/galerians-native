math.randomseed(828)
return function(case, gpr, memory)
    if case > 10 then return end
    memory.u16(0x801e2282)[0] = math.random(0, 0xffff)
    return 'any'
end, nil, {
    vsync = true,
    -- sendPlay gives two bytes and addCommand copies four, into the first command of a group. The other two are left over on the stack.
    leftover = function(address)
        local at = address - 0x801eb6e8
        return at >= 0 and at < 16 * 112 and (at % 112 == 22 or at % 112 == 23)
    end,
}
