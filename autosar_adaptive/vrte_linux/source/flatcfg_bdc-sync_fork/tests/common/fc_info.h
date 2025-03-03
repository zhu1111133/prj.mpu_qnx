/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_FC_INFO_H
#define COMMON_FC_INFO_H

#include "flatbuffers/vrte.h"

#define REQUIRE_SEMICOLON() static_assert(true, "")

#define DEFINE_GENERATED_FC_INFO(name, major, minor)        \
namespace flatbuffers {                                     \
namespace vrte {                                            \
    class name : public FcBase<name> {                      \
    private:                                                \
        static constexpr int32_t _versionMajor() noexcept { \
            return static_cast<int32_t>(major##L);          \
        }                                                   \
        static constexpr int32_t _versionMinor() noexcept { \
            return static_cast<int32_t>(minor##L);          \
        }                                                   \
        static constexpr const char * _name() noexcept {    \
            return #name;                                   \
        }                                                   \
        friend FcBase<name>;                                \
    };                                                      \
}                                                           \
}                                                           \
REQUIRE_SEMICOLON()

#endif  // COMMON_FC_INFO_H
