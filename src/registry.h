// Every ported function registers itself here, under the guest address it replaces.
#pragma once

#include "guest.h"

namespace guest {

struct Function {
    u32 address;
    const char* name;
    bool returnsValue;
    unsigned argumentCount;
    // Reads arguments from a0-a3 and the caller's stack, returns what goes in v0.
    u32 (*invoke)(const u32* registers, u32 sp);
    // The same shape, wrong on purpose. A differential test that lets it through is a broken test.
    u32 (*invokeBroken)(const u32* registers, u32 sp);
    // Not a port: the original, moved to this address, called through the host for the sake of the trip.
    u32 passthrough;
    Function* next;
};

void add(Function* function);

namespace detail {
template <auto F>
struct Thunk;

template <typename R, typename... Args, R (*F)(Args...)>
struct Thunk<F> {
    static constexpr bool c_returnsValue = !std::is_void_v<R>;
    static constexpr unsigned c_argumentCount = sizeof...(Args);
    static u32 invoke(const u32* registers, u32 sp) { return expand(registers, sp, std::index_sequence_for<Args...>{}); }

  private:
    static u32 argument(const u32* registers, u32 sp, unsigned n) {
        return n < 4 ? registers[n] : read<u32>(sp + n * 4);
    }
    template <size_t... N>
    static u32 expand(const u32* registers, u32 sp, std::index_sequence<N...>) {
        if constexpr (c_returnsValue) {
            return toRegister(F(fromRegister<Args>(argument(registers, sp, N))...));
        } else {
            F(fromRegister<Args>(argument(registers, sp, N))...);
            return 0;
        }
    }
};
}  // namespace detail

struct Registration {
    explicit Registration(Function* function) { add(function); }
};

#define PORT(ADDRESS, NAME, BROKEN)                                                                  \
    static_assert(std::is_same_v<decltype(&NAME), decltype(&BROKEN)>);                               \
    static ::guest::Function s_##NAME{ADDRESS,                                                       \
                                      #NAME,                                                         \
                                      ::guest::detail::Thunk<&NAME>::c_returnsValue,                 \
                                      ::guest::detail::Thunk<&NAME>::c_argumentCount,                \
                                      &::guest::detail::Thunk<&NAME>::invoke,                        \
                                      &::guest::detail::Thunk<&BROKEN>::invoke,                      \
                                      0,                                                             \
                                      nullptr};                                                      \
    static ::guest::Registration s_register_##NAME(&s_##NAME);

}  // namespace guest
