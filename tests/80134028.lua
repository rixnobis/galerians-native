-- In the captured states the movie is playing, and here it goes on from its beginning: that place is at +38h, in BCD, two seconds further than on the disc.
local ffi = require 'ffi'
local function at(ram)
    local movie = ram + ffi.cast('uint32_t*', ram + 0x1c0018)[0] % 0x200000 + 0x38
    local function decimal(byte) return bit.rshift(byte, 4) * 10 + bit.band(byte, 15) end
    return (decimal(movie[0]) * 60 + decimal(movie[1])) * 75 + decimal(movie[2]) - 150
end
math.randomseed(251)
return function(case, gpr, memory)
    if case > 20 then return end
    local movie = memory.u32(0x801c0018)[0]
    memory.u32(movie + 40)[0], memory.u32(movie + 44)[0], memory.u32(movie + 48)[0], memory.u32(movie + 52)[0] = case % 2, math.random(0, 1), math.random(0, 1), 1
    -- The next frame is there, as in tests/801340c8.lua.
    local ring, index = memory.u32(0x801cded8)[0], memory.u32(0x801cdec4)[0]
    memory.u16(ring + index * 32)[0] = 2
    local data = memory.u16(ring + memory.u32(0x801cdedc)[0] * 32 + index * 2016)
    data[0], data[1], data[2], data[3] = 16 + case, 0x3800, 1, 2
    for i = 4, 64 do data[i] = 0x7fc0 end
    return 'any'
end, nil, { drive = { at = at } }
