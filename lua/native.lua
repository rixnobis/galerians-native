-- The host library, seen from Lua. Mirrors the C interface at the end of src/runtime.cpp.
local ffi = require 'ffi'

ffi.cdef [[
typedef struct { uint32_t done, fiber, v0, pc, arguments[4], sp; } GalStep;
typedef struct { uint32_t address; const char* name; uint32_t returnsValue, argumentCount; } GalFunction;
void galInit(void* ram, void* scratch);
void galGte(uint32_t* registers);
void galGteCommand(uint32_t code);
uint32_t galFunction(uint32_t index, GalFunction* out);
uint32_t galStart(uint32_t address, uint32_t broken, const uint32_t* registers, uint32_t sp, GalStep* step);
uint32_t galResume(uint32_t fiber, uint32_t v0, uint32_t a3, GalStep* step);
void galAbandon(uint32_t fiber);
const char* galFault();
void galPassthrough(uint32_t address, uint32_t thunk);
uint32_t galHash(uint32_t address, uint32_t instructions);
]]

local root = os.getenv('GAL_ROOT') or '.'
local lib = ffi.load(root .. '/build/libgalerians.so')
lib.galInit(PCSX.getMemPtr(), PCSX.getScratchPtr())
lib.galGte(ffi.cast('uint32_t*', PCSX.getRegisters().CP2D.r))

local M = { lib = lib, functions = {}, byAddress = {} }

local f = ffi.new('GalFunction[1]')
local index = 0
while lib.galFunction(index, f) ~= 0 do
    local entry = {
        address = tonumber(f[0].address),
        name = ffi.string(f[0].name),
        returnsValue = f[0].returnsValue ~= 0,
        argumentCount = tonumber(f[0].argumentCount),
    }
    table.insert(M.functions, entry)
    M.byAddress[entry.address] = entry
    index = index + 1
end
table.sort(M.functions, function(a, b) return a.address < b.address end)

function M.passthrough(address, thunk)
    lib.galPassthrough(address, thunk)
    M.byAddress[address] = { address = address, name = 'passthrough', returnsValue = true, argumentCount = 4 }
end

function M.fault()
    local text = ffi.string(lib.galFault())
    return text ~= '' and text or nil
end

return M
