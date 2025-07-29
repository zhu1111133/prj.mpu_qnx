// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/utl/unique_id.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_UNIQUE_ID_H_
#define UCM_AAP_LIBRARY_LIB_UTL_UNIQUE_ID_H_

#include <atomic>
#include <cstdint>

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/types.h"
#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

extern "C" {
bool getmac(uint8_t* buff, size_t size);
}

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class UniqueId final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_UniqueId, CTor);
    FRIEND_TEST(Test_ucm_lib_utl_UniqueId, gettime);
#endif

public:
    using uuid_type_t = std::uint8_t[16];

    class UUID
    {
#if defined(UCMS_GTEST_SOURCES)
        FRIEND_TEST(Test_ucm_lib_utl_UniqueId, CTor);
        FRIEND_TEST(Test_ucm_lib_utl_UniqueId, shortstr);
        FRIEND_TEST(Test_ucm_lib_utl_UniqueId, gettime);
#endif

    public:
        // copy semantics
        UUID(const UUID&)            = delete;
        UUID& operator=(const UUID&) = delete;

        // move semantic
        UUID(UUID&&)            = default;
        UUID& operator=(UUID&&) = default;

        explicit UUID() noexcept(true);
        //explicit UUID(const fun::string& value);
        virtual ~UUID() = default;

        inline const uuid_type_t& bin_value() const noexcept
        {
            return bin_value_;
        }
#if 0
        inline const fun::string& str_value() const noexcept
        {
            return str_value_;
        }

        inline const fun::string& string_id() const noexcept
        {
            return string_id_;
        }
#endif

        inline const char* c_str() const noexcept
        {
            if (str_value_.empty()) {
                return nullptr;
            }
            else {
                return str_value_.c_str();
            }
        }

        inline const std::uint32_t& stime32() const noexcept
        {
            return stime32_;
        }

        inline const std::uint64_t& stime64() const noexcept
        {
            return stime64_;
        }

        inline fun::string short_str() const noexcept
        {
            if (str_value_.length() >= 4U) {
                // use the first (low time) part for reasonable distinction
                // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
                return str_value_.substr(0U, 4U);
            }

            return fun::string();
        }

        lib::err::Error init() noexcept;

        static bosch::vrte::ucm::id_type gettime_id() noexcept;
        //static void to_binary(uuid_type_t& bin, const fun::string& str);
        static fun::string to_string(const uuid_type_t value);
        static fun::string string_id(const uuid_type_t value);

    private:
        uuid_type_t bin_value_{};
        fun::string str_value_{};
        fun::string string_id_{};
        std::uint32_t stime32_{};
        std::uint64_t stime64_{};
    };

    // copy semantics
    UniqueId(const UniqueId&)            = delete;
    UniqueId& operator=(const UniqueId&) = delete;

    // move semantic
    UniqueId(UniqueId&&)            = delete;
    UniqueId& operator=(UniqueId&&) = delete;
    ~UniqueId()                     = default;

    static lib::fun::Result<UniqueId::UUID, lib::err::Error>
    generate() noexcept(true);

    static lib::fun::Result<uint64_t, lib::err::Error> random_uint64() noexcept;

private:
    static std::uint8_t macaddr_[6];
    UniqueId() noexcept = default;
};

inline bool operator==(const UniqueId::UUID& lhs, const UniqueId::UUID& rhs)
{
    const UniqueId::uuid_type_t& rhsbin{rhs.bin_value()};
    const UniqueId::uuid_type_t& lhsbin{lhs.bin_value()};

    for (unsigned i{0U}; i < sizeof(UniqueId::uuid_type_t); i++) {
        if (rhsbin[i] != lhsbin[i]) {
            return false;
        }
    }
    return true;
}

inline bool operator!=(const UniqueId::UUID& lhs, const UniqueId::UUID& rhs)
{
    return !(lhs == rhs);
}

inline std::ostream&
operator<<(std::ostream& os, const UniqueId::uuid_type_t uuid)
{
    os << UniqueId::UUID::to_string(uuid);
    return os;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_UNIQUE_ID_H_
