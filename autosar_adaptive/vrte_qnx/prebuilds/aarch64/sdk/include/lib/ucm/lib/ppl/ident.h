//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/ppl/ident.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/types.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Ident ident.h ucm/lib/ppl/ident.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Identity (lookup key) for the processing pipeline system.
/// The class is designed to serve as a key in associative containers. It might
/// also be convenient to use the Ident::key_ directly in such containers.
/// Operator overloads for comparison and the relevant (for working with
/// associative containers) std:: template specialisations are provided.
///
class Ident final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__Ident, common);
    FRIEND_TEST(TestUT__ucm_lib_ppl__Ident, operators);
#endif

public:
    /// @brief Construct an identity with an invalid key.
    explicit Ident() noexcept = default;

    /// @brief Construct an identity with the given key.
    explicit Ident(key_type key) noexcept;

    Ident(Ident&&) noexcept      = default;
    Ident(const Ident&) noexcept = default;

    Ident& operator=(Ident&&) noexcept      = default;
    Ident& operator=(const Ident&) noexcept = default;

    ~Ident() = default;

    /// @brief Return the key associated with the identity.
    /// @returns A copy of the key_ member variable.
    key_type key() const noexcept;

    /// @brief Evaluate Ident object in boolean context.
    /// @returns true if the key is valid, false otherwise.
    explicit operator bool() const noexcept;

private:
    key_type key_{invalid_key()};
};

inline key_type Ident::key() const noexcept
{
    return key_;
}

inline Ident::operator bool() const noexcept
{
    return key_ != invalid_key();
}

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
// coverity[autosar_cpp14_m17_0_2_violation] This is template specialization of `equal_to` function object for ucm::lib::ppl::Ident class
struct equal_to<bosch::vrte::ucm::lib::ppl::Ident>
{
    using Entry = bosch::vrte::ucm::lib::ppl::Ident;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] This is template specialization of `less` function object for ucm::lib::ppl::Ident class
struct less<bosch::vrte::ucm::lib::ppl::Ident>
{
    using Entry = bosch::vrte::ucm::lib::ppl::Ident;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs < rhs;
    }
};

}  // namespace std

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__IDENT_H_
