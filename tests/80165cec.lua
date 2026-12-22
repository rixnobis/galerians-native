-- Every action from -1 to 25 in every configuration from -1 to 6, with random buttons and with all of them.
math.randomseed(58)
return function(case, gpr, memory)
    local n = case - 1
    if n >= 27 * 8 * 8 then return end
    local action, configuration, round = n % 27 - 1, math.floor(n / 27) % 8 - 1, math.floor(n / 216)
    gpr[4] = action % 0x100000000
    gpr[5] = round == 0 and 0xffffffff or math.random(0, 0xffff)
    memory.s16(0x801afdf4)[0] = configuration
    return configuration < 0 and 'no such configuration' or configuration > 5 and 'no such configuration'
        or 'configuration ' .. configuration
end
