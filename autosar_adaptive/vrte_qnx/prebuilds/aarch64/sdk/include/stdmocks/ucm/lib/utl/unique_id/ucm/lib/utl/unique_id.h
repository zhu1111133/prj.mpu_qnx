//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/unique_id.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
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

#include "ucm/mock/sequence.h"

inline bool getmac(uint8_t*, size_t) noexcept
{
    return ::bosch::vrte::ucm::mock::Sequence::pop<bool>();
}

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class UniqueId final : virtual protected ucm::mock::Sequence
{
public:
    using uuid_type_t = std::uint8_t[16];

    class UUID
    {
    public:
        // copy semantics
        UUID(const UUID&)            = delete;
        UUID& operator=(const UUID&) = delete;

        // move semantic
        UUID(UUID&&)            = default;
        UUID& operator=(UUID&&) = default;

        explicit UUID() noexcept(true) {};
        explicit UUID(const fun::string&) {};
        ~UUID() = default;

        inline const uuid_type_t& bin_value() const noexcept
        {
            return pop<uuid_type_t const&>();
        }

        inline const fun::string& str_value() const noexcept
        {
            return pop<fun::string const&>();
        }

        inline const fun::string& string_id() const noexcept
        {
            return pop<fun::string const&>();
        }

        inline const char* c_str() const noexcept { return pop<const char*>(); }

        inline auto& stime32() const noexcept { return pop<std::uint32_t&>(); }

        inline auto& stime64() const noexcept { return pop<std::uint64_t&>(); }

        inline fun::string short_str() const noexcept
        {
            {
                return pop<fun::string>();
            }
        }

        lib::err::Error init() noexcept
        {
            return lib::err::Error(lib::err::UCMCode::kSuccess);
        }

        static bosch::vrte::ucm::id_type gettime_id() noexcept
        {
            return ::bosch::vrte::ucm::mock::Sequence::pop<
                bosch::vrte::ucm::id_type>();
        }
        static void to_binary(uuid_type_t&, const fun::string&) { pop<void>(); }
        static fun::string to_string(const uuid_type_t)
        {
            return pop<fun::string>();
        }
        static fun::string string_id(const uuid_type_t)
        {
            return pop<fun::string>();
        }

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

    static lib::fun::Result<UniqueId::UUID, lib::err::Error>
    generate() noexcept(true)
    {
        using Result = lib::fun::Result<UniqueId::UUID, lib::err::Error>;
        auto uuid    = UniqueId::UUID();
        auto error   = uuid.init();
        if (error) {
            return Result(error);
        }
        else {
            return Result(std::move(uuid));
        }
    }

    static lib::fun::Result<uint64_t, lib::err::Error> random_uint64() noexcept;

private:
    static std::uint8_t macaddr_[6];
    static std::atomic_uint32_t counter_;

    static void gettime(std::uint32_t&, std::uint32_t&) noexcept(true)
    {
        pop<void>();
    }
    UniqueId() noexcept(true) { pop<void>(); }
};

inline bool operator==(const UniqueId::UUID&, const UniqueId::UUID&)
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool operator!=(const UniqueId::UUID&, const UniqueId::UUID&)
{
    return ucm::mock::Sequence::pop<bool>();
}

inline std::ostream& operator<<(std::ostream& os, const UniqueId::uuid_type_t)
{
    return os;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_UNIQUE_ID_H_
