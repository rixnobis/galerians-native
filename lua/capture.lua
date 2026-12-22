-- Records the state of the machine at the entry of a function, from real play.
--   GAL_FUNCTION  "<entry hex> <instruction count>", several separated by semicolons    GAL_SCRIPT  the play script
--   GAL_KEEP      how many calls to keep, 64 by default
-- Needs -interpreter -debugger. Every call in the controlled stretches is followed instruction by
-- instruction, so the branch edges are those of all the play, not of the calls that were kept. A call is
-- kept when it takes an edge no kept call has taken; so are the first eight; the rest of the budget goes to calls spread over
-- the session, at a spacing that grows by a quarter each time.
local ffi = require 'ffi'
package.path = os.getenv('GAL_ROOT') .. '/lua/?.lua;' .. package.path
local play = require 'play'

local keep = tonumber(os.getenv('GAL_KEEP') or '64')
local out = os.getenv('GAL_OUT')

local ram, scratch, regs = PCSX.getMemPtr(), PCSX.getScratchPtr(), PCSX.getRegisters()
-- Follows one function.
local function follow(entry, count)
    local shadow = ffi.new('uint8_t[?]', 0x200000 + 0x400)
    local gpr = ffi.new('uint32_t[34]')
    local cop2 = ffi.new('uint32_t[64]')

    local calls, kept, edges, newEdges = 0, 0, {}, 0
    local current, previous, fresh, spacing, nextSample = nil, nil, false, 1, 1
    local handles, returned = {}, false

    local function save()
        kept = kept + 1
        local f = assert(io.open(string.format('%s/%08x.%03d.state', out, entry, kept), 'wb'))
        f:write(ffi.string(gpr, 34 * 4), ffi.string(cop2, 64 * 4), ffi.string(shadow, 0x200000 + 0x400))
        f:close()
    end

    -- Register written by the first instruction, or nil. A load in the delay slot of the call lands after
    -- that instruction, so the registers are taken again on the second one, bar the one it wrote.
    local function destination(code)
        local op = bit.rshift(code, 26)
        if op == 0 then return bit.band(bit.rshift(code, 11), 31) end
        if (op >= 8 and op < 16) or (op >= 32 and op < 40) then return bit.band(bit.rshift(code, 16), 31) end
    end

    local function finish()
        if not current then return end
        calls = calls + 1
        local wanted = fresh or calls <= 8
        if not wanted and calls >= nextSample then
            wanted = true
            spacing = math.max(spacing + 1, math.floor(spacing * 1.25))
            nextSample = calls + spacing
        end
        if wanted and kept < keep then save() end
        current = nil
    end

    local function onInstruction(pc)
        pc = bit.tobit(pc) % 0x100000000
        -- A loop can branch back to the first instruction; only a return in between makes it a new call.
        if pc == entry and (not current or returned) then
            finish()
            returned = false
            current, previous, fresh = 1, nil, false
            ffi.copy(gpr, regs.GPR.r, 34 * 4)
            ffi.copy(cop2, regs.CP2D.r, 32 * 4)
            ffi.copy(cop2 + 32, regs.CP2C.r, 32 * 4)
            ffi.copy(shadow, ram, 0x200000)
            ffi.copy(shadow + 0x200000, scratch, 0x400)
        elseif not current then
            return true
        end
        if current == 2 then
            local code = ffi.cast('uint32_t*', ram + entry % 0x200000)[0]
            local skip = destination(tonumber(code))
            for i = 1, 31 do
                if i ~= skip then gpr[i] = regs.GPR.r[i] end
            end
        end
        if previous then
            local edge = previous * 0x10000 + (pc - entry) / 4
            if not edges[edge] then
                edges[edge] = 0
                newEdges = newEdges + 1
                fresh = true
            end
            edges[edge] = edges[edge] + 1
        end
        previous = (pc - entry) / 4
        if previous > 0 then
            local before = tonumber(ffi.cast('uint32_t*', ram + (pc - 4) % 0x200000)[0])
            returned = bit.band(before, 0xfc1fffff) == 0x00000008
        end
        current = current + 1
        return true
    end

    local function arm(on)
        if on and not handles.range then
            handles.range = PCSX.addBreakpoint(entry, 'Exec', count * 4, 'capture', onInstruction)
        elseif on then
            handles.range:enable()
        elseif handles.range then
            finish()
            handles.range:disable()
        end
    end
    table.insert(play.onControl, arm)

    play.onQuit = play.onQuit or {}
    table.insert(play.onQuit, function()
            finish()
            local f = assert(io.open(string.format('%s/%08x.edges', out, entry), 'w'))
            for edge, times in pairs(edges) do
                f:write(string.format('%d %d %d\n', math.floor(edge / 0x10000), edge % 0x10000, times))
            end
            f:close()
            print(string.format('CAPTURE %08x calls %d kept %d edges %d', entry, calls, kept, newEdges))
    end)
end

for entry, count in os.getenv('GAL_FUNCTION'):gmatch('(%x+)%s+(%d+)') do follow(tonumber(entry, 16), tonumber(count)) end
