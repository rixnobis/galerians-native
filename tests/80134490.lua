-- Every now and then the drive doesn't take what it is told.
return function(case)
    if case > 4 then return end
    return 'the drive says no at first'
end, nil, { drive = { takes = function(_, count) return count % 3 == 0 end } }
