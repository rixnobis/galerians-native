-- Begins with a state of 8011fe44.
math.randomseed(647)
-- Without a disc the player shows the name of the movie for a while.
return function(case, gpr, memory)
    if case > 4 then return end
    memory.u32(0x80193dfc)[0] = 0
    return 'the same thing'
end, function(frame, memory)
    memory.u32(0x80193dfc)[0] = 0
    -- The letters are drawn, so there is room for new ones.
    memory.u32(0x801bc8dc)[0] = 0x801bc8e0
end
