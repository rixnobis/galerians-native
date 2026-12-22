-- Plays with ports in place of the functions they replace.
--   GAL_SCRIPT       the play script            GAL_INSTALL  the frame to install at, 5000 by default, "boot" for before the game starts, or "none" to play the unmodified game
--   GAL_PASSTHROUGH  "<entry hex> <entry hex> ...": originals to route through the host and back, to test the link
--   GAL_SKIP         "<entry hex> ...": ports to leave out, to find which one a difference comes from
--   GAL_EMPTY        with "boot": what is behind the two instructions of every hook becomes a break, to see that nothing of it runs any more
--   GAL_BROKEN       use the wrong-on-purpose versions
-- Works on either CPU core.
local ffi = require 'ffi'
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path
local play = require 'play'
local native = require 'native'
local shim = require 'shim'

-- Free for as long as the game runs: above the kernel, below the executable.
local BASE = 0x80010000
local ram = PCSX.getMemPtr()
local function u32(address) return ffi.cast('uint32_t*', ram + address % 0x200000) end

local sizes = {}
for line in io.lines(os.getenv('GAL_ROOT') .. '/functions.tsv') do
    local entry, count, _, hash = line:match('^(%x+)\t(%d+)\t(%d+)\t(%x+)')
    if entry then sizes[tonumber(entry, 16)] = { tonumber(count), tonumber(hash, 16) } end
end

local wanted = os.getenv('GAL_INSTALL') or '5000'
local none = wanted == 'none'
local boot = wanted == 'boot'

local hooked = {}
-- The executable is read from one end to the other, and behind the game's code is as much again of libraries and data. So there is a while in which all that is replaced is there, and nothing of it has run.
local function isLoaded()
    for address = #native.functions, 1, -1 do
        local port = native.functions[address]
        local known = sizes[port.address]
        if not known or native.lib.galHash(port.address, known[1]) ~= known[2] then return false end
    end
    return true
end

local function install()
    for i = 0, 0x3ff do
        -- Before the game starts there can be something left from the BIOS, which is of no use any more.
        if u32(BASE)[i] ~= 0 and not boot then error(string.format('%08x is in use', BASE + i * 4)) end
    end
    shim.broken = os.getenv('GAL_BROKEN') ~= nil
    shim.install(BASE)
    local skip = os.getenv('GAL_SKIP') or ''
    for _, port in ipairs(native.functions) do
        if not skip:find(string.format('%08x', port.address)) then
            local known = assert(sizes[port.address], port.name .. ' is not in functions.tsv')
            assert(native.lib.galHash(port.address, known[1]) == known[2], port.name .. ' is not the code that was ported')
            table.insert(hooked, port.address)
        end
    end
    local thunk = BASE + 0x400
    for text in (os.getenv('GAL_PASSTHROUGH') or ''):gmatch('%x+') do
        local entry = tonumber(text, 16)
        local code, copy = u32(entry), u32(thunk)
        copy[0], copy[1] = code[0], code[1]
        copy[2] = bit.bor(0x08000000, bit.rshift(bit.band(entry + 8, 0x0fffffff), 2))
        copy[3] = 0
        native.passthrough(entry, thunk)
        table.insert(hooked, entry)
        thunk = thunk + 16
    end
    for _, address in ipairs(hooked) do shim.hook(address) end
    if boot and os.getenv('GAL_EMPTY') then
        local hooks, count = {}, 0
        for _, address in ipairs(hooked) do hooks[address], hooks[address + 4] = true, true end
        for _, address in ipairs(hooked) do
            for at = address, address + (sizes[address][1] - 1) * 4, 4 do
                if not hooks[at] and u32(at)[0] ~= 13 then u32(at)[0], count = 13, count + 1 end
            end
        end
        PCSX.invalidateCache()
        print(string.format('LIVE %d instructions of the original taken out', count))
    end
    print(string.format('LIVE %d functions hooked at frame %d', #hooked, play.frame))
end

local at = (none or boot) and math.huge or assert(tonumber(wanted), 'GAL_INSTALL is a frame, "boot" or "none"')
local installed = false
local function fail(what)
    print('LIVE FAILED ' .. what)
    play.failed = true
    PCSX.quit(1)
end
local blanksInside = 0
table.insert(play.onFrame, function(frame)
    if shim.suspended > 0 then blanksInside = blanksInside + 1 end
    if boot and not installed and isLoaded() then at = frame end
    if frame == at then
        install()
        installed = true
    elseif frame > at and not installed then
        -- A saved state from later than that: nothing would be hooked, and everything would look right.
        installed = true
        fail(string.format('GAL_INSTALL is %d and the run is at frame %d already', at, frame))
    end
    -- Loading a state brings back the code as it was then.
    if frame > at and #hooked > 0 and not shim.isPatched(hooked[1]) then
        for _, address in ipairs(hooked) do shim.patch(address) end
        print('LIVE patched again at frame ' .. frame)
    end
end)
play.onQuit = {
    function()
        if #hooked == 0 and not none then fail('nothing was hooked') end
        for address, count in pairs(shim.calls) do
            print(string.format('LIVE %08x %s calls %d', address, native.byAddress[address].name, count))
        end
        print(string.format('LIVE calls back into the guest %d, deepest nesting %d, vertical blanks while one was waiting %d, '
            .. 'waiting at the end %d, dropped with their tasks %d', shim.nested, shim.maxDepth, blanksInside, shim.suspended, shim.dropped))
    end,
}
