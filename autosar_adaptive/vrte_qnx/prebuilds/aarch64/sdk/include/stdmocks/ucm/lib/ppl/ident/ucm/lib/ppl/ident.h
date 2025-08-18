//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/ident/ucm/lib/ppl/ident.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Ident final : virtual protected ucm::mock::Sequence
{
public:
    explicit Ident() noexcept = default;

    explicit Ident(key_type) noexcept {}

    Ident(Ident&&) noexcept      = default;
    Ident(const Ident&) noexcept = default;

    Ident& operator=(Ident&&) noexcept      = default;
    Ident& operator=(const Ident&) noexcept = default;

    ~Ident() = default;

    key_type key() const noexcept { return pop<key_type>(); }

    explicit operator bool() const noexcept { return pop<bool>(); }
};

inline bool operator<(const Ident& lhs, const key_type& rhs) noexcept
{
    return lhs.key() < rhs;
}

inline bool operator<(const key_type& lhs, const Ident& rhs) noexcept
{
    return lhs < rhs.key();
}

inline bool operator<(const Ident& lhs, const Ident& rhs) noexcept
{
    return lhs.key() < rhs.key();
}

inline bool operator==(const Ident& lhs, const key_type& rhs) noexcept
{
    return lhs.key() == rhs;
}

inline bool operator==(const key_type& lhs, const Ident& rhs) noexcept
{
    return lhs == rhs.key();
}

inline bool operator==(const Ident& lhs, const Ident& rhs) noexcept
{
    return lhs.key() == rhs.key();
}

inline bool operator!=(const Ident& lhs, const key_type& rhs) noexcept
{
    return !(lhs == rhs);
}

inline bool operator!=(const key_type& lhs, const Ident& rhs) noexcept
{
    return !(lhs == rhs);
}

inline bool operator!=(const Ident& lhs, const Ident& rhs) noexcept
{
    return !(lhs == rhs);
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {

template <>
struct hash<bosch::vrte::ucm::lib::ppl::Ident>
{
    using Entry = bosch::vrte::ucm::lib::ppl::Ident;

    std::size_t operator()(const Entry& entry) const noexcept
    {
        using namespace bosch::vrte;
        return std::hash<ucm::lib::ppl::key_type>{}(entry.key());
    }
};

template <>
struct equal_to<bosch::vrte::ucm::lib::ppl::Ident>
{
    using Entry = bosch::vrte::ucm::lib::ppl::Ident;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
struct less<bosch::vrte::ucm::lib::ppl::Ident>
{
    using Entry = bosch::vrte::ucm::lib::ppl::Ident;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs < rhs;
    }
};

}  // namespace std

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_
