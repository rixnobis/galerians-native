math.randomseed(183)
-- When the lid is open, and what the library says about the disc: by the frame.
local opens, closes, ready, kind, refuses, turns
return function(case, gpr, memory)
    if case > 24 then return end
    -- The disc in the drive is the first.
    gpr[4] = case % 3
    opens, closes, ready, kind, turns = math.random(1, 8), nil, 2, 2, 0
    closes, refuses = opens + math.random(1, 8), nil
    if case % 8 == 4 then turns = 40 end
    if case % 8 == 5 then ready = 5 end
    if case % 8 == 6 then kind = 1 end
    if case % 8 == 7 then refuses = 19 end
    if case % 8 == 0 then opens, closes = 300, 300 end
    return ({ [0] = 'nobody opens it', 'a disc', 'a disc', 'a disc', 'takes its time to turn', 'never ready', 'music', 'no contents' })[case % 8]
end, nil, { drive = {
    status = function(frame) return not opens and 2 or frame >= opens and frame < closes and 16 or frame % 90 > 80 and refuses and 16 or frame < closes + turns and 0 or 2 end,
    ready = function() return ready or 2 end,
    kind = function() return kind or 2 end,
    takes = function(command, count) return command ~= refuses or count % 5 == 0 end,
} }
