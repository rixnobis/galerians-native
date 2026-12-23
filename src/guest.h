// The guest side as host code sees it: RAM, scratchpad, 32-bit pointers, and calls back into MIPS.
#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace guest {

using u8 = uint8_t;
using s8 = int8_t;
using u16 = uint16_t;
using s16 = int16_t;
using u32 = uint32_t;
using s32 = int32_t;
using u64 = uint64_t;
using s64 = int64_t;

// Set by the harness before anything runs.
extern u8* g_ram;
extern u8* g_scratch;
extern u32* g_gte;

// A guest access the port should not have made: unmapped, hardware, or misaligned. The first one is
// kept, and any one of them fails a differential test.
void fault(u32 address, const char* why);

inline u8* translate(u32 address, u32 size) {
    if (address & (size - 1)) {
        fault(address, "misaligned");
        return nullptr;
    }
    const u32 physical = address & 0x1fffffff;
    if (physical < 0x00800000) return g_ram + (physical & 0x1fffff);
    if ((physical >= 0x1f800000) && (physical + size <= 0x1f800400)) return g_scratch + (physical - 0x1f800000);
    fault(address, "not RAM or scratchpad");
    return nullptr;
}

// What ctc2 does, for the few things there is no library function for. Some of the control registers have 16 bits and read back with their sign.
inline void setGteControl(u32 which, u32 value) {
    const bool isShort = which == 4 || which == 12 || which == 20 || which == 26 || which == 27 || which == 29 || which == 30;
    g_gte[32 + which] = isShort ? u32(s32(s16(value))) : value;
}

// A signed division the way the compiler guarded it: the two cases that trap in the original are faults here.
inline s32 divide(s32 a, s32 b) {
    if (b == 0 || (b == -1 && a == INT32_MIN)) {
        fault(b, b ? "division overflows" : "division by zero");
        return 0;
    }
    return a / b;
}

template <typename T>
inline T read(u32 address) {
    static_assert(std::is_integral_v<T> && sizeof(T) <= 4);
    const u8* p = translate(address, sizeof(T));
    return p ? *reinterpret_cast<const T*>(p) : T(0);
}

template <typename T>
inline void write(u32 address, std::type_identity_t<T> value) {
    static_assert(std::is_integral_v<T> && sizeof(T) <= 4);
    if (u8* p = translate(address, sizeof(T))) *reinterpret_cast<T*>(p) = value;
}

// A field or an array element in guest memory. Reading and assigning go through translate().
template <typename T>
class Ref {
  public:
    explicit Ref(u32 address) : m_address(address) {}
    operator T() const { return read<T>(m_address); }
    Ref& operator=(T value) {
        write<T>(m_address, value);
        return *this;
    }
    Ref& operator=(const Ref& other) { return *this = T(other); }
    Ref& operator+=(T value) { return *this = T(T(*this) + value); }
    Ref& operator-=(T value) { return *this = T(T(*this) - value); }
    Ref& operator|=(T value) { return *this = T(T(*this) | value); }
    Ref& operator&=(T value) { return *this = T(T(*this) & value); }
    u32 address() const { return m_address; }

  private:
    u32 m_address;
};

// A guest address with a type. For an integral T it indexes elements; for a structure T it hands out
// a T, which is a view built on the address: struct Foo : guest::View { FIELD(u16, count, 0x04); };
template <typename T>
class Ptr {
  public:
    Ptr() = default;
    explicit Ptr(u32 address) : m_address(address) {}
    u32 address() const { return m_address; }
    explicit operator bool() const { return m_address != 0; }
    bool operator==(const Ptr&) const = default;

    static constexpr u32 stride() {
        if constexpr (std::is_integral_v<T>) {
            return sizeof(T);
        } else {
            return T::c_size;
        }
    }
    Ptr operator+(s32 n) const { return Ptr(m_address + n * s32(stride())); }
    Ptr operator-(s32 n) const { return Ptr(m_address - n * s32(stride())); }
    Ptr& operator++() {
        m_address += stride();
        return *this;
    }
    Ptr operator++(int) {
        Ptr old = *this;
        m_address += stride();
        return old;
    }
    auto operator*() const { return (*this)[0]; }
    auto operator[](s32 n) const {
        if constexpr (std::is_integral_v<T>) {
            return Ref<T>((*this + n).address());
        } else {
            return T{{(*this + n).address()}};
        }
    }

  private:
    u32 m_address = 0;
};

struct View {
    u32 base;
};

#define FIELD(type, name, offset) \
    ::guest::Ref<type> name() const { return ::guest::Ref<type>(base + (offset)); }
#define FIELD_PTR(type, name, offset) \
    ::guest::Ptr<type> name() const { return ::guest::Ptr<type>(::guest::read<::guest::u32>(base + (offset))); }
#define FIELD_ARRAY(type, name, offset) \
    ::guest::Ptr<type> name() const { return ::guest::Ptr<type>(base + (offset)); }

namespace detail {
u32 callGuest(u32 pc, const u32* args, unsigned count);

template <typename T>
u32 toRegister(T value) {
    if constexpr (std::is_integral_v<T>) {
        // o32 widens by the sign of the declared type.
        return u32(s32(value));
    } else {
        return value.address();
    }
}

template <typename T>
T fromRegister(u32 value) {
    if constexpr (std::is_integral_v<T>) {
        return T(value);
    } else {
        return T(value);
    }
}
}  // namespace detail

// What the guest function called last left in $a3, for the callers that hand it on without meaning to.
u32 leftoverA3();

// What $s0 had when the function the guest called was entered. That is the caller's, and there is one function that takes it for its own.
u32 leftoverS0();

// Room on the guest's stack, for what a port has to hand to MIPS code by address. It is taken from below the caller's $sp, and lasts as long as the object.
class Stack {
  public:
    explicit Stack(u32 size);
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    u32 address() const { return m_address; }

  private:
    u32 m_address, m_size;
};

// Calls MIPS code still living in the guest. The calling host function is suspended while the
// emulator runs it, interrupts and all.
template <typename R = void, typename... Args>
R call(u32 pc, Args... args) {
    const u32 registers[sizeof...(Args) + 1] = {detail::toRegister(args)..., 0};
    const u32 v0 = detail::callGuest(pc, registers, sizeof...(Args));
    if constexpr (!std::is_void_v<R>) return detail::fromRegister<R>(v0);
}

}  // namespace guest
