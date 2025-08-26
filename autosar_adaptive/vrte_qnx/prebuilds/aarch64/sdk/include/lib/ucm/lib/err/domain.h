//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/err/domain.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__DOMAIN_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__DOMAIN_H_

#if defined(UCMS_GTEST_SOURCES)
#include <gtest/gtest_prod.h>
#endif

#include "ucm/lib/err/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

// -Wdelete-non-virtual-dtor
#if defined(__GNUC__)
// RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

/// @brief Encapsulation of an error domain.
///
/// An error domain is the controlling entity for ErrorCode's error code values,
/// and defines the mapping of such error code values to textual representations.
///
/// This class is a literal type, and subclasses are strongly advised
/// to be literal types as well.
class Domain
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_err__Domain, Test__CTor);
#endif

public:
    Domain(Domain&&)                 = delete;
    Domain(const Domain&)            = delete;

    Domain& operator=(Domain&&)      = delete;
    Domain& operator=(const Domain&) = delete;

    /// @brief Returns the unique domain identifier.
    /// @returns the identifier
    constexpr int id() const noexcept { return id_; }

    /// @brief Returns the name of this error domain.
    /// The returned pointer remains owned by class Domain and
    /// shall not be freed by clients.
    /// @returns the name as a null-terminated string, never nullptr
    virtual char const* name() const noexcept                    = 0;

    /// @brief Returns a textual representation of the given error code.
    /// It is a violation if the ErrorCode did not originate from this error
    /// domain. The returned pointer remains owned by the Domain subclass and
    /// shall not be freed by clients.
    /// @param value  the domain-specific error code value
    /// @returns the text as a null-terminated string, never nullptr
    virtual char const* message(value_type value) const noexcept = 0;

    /// @brief Compares for equality with another Domain instance.
    /// Two Domain instances compare equal when their identifiers
    /// (returned by id()) are equal.
    /// @param other  the other instance
    /// @returns true if @a other is equal to *this, false otherwise
    constexpr bool operator==(const Domain& other) const noexcept
    {
        return id() == other.id();
    }

    /// @brief Compares for non-equality with another Domain instance.
    /// @param other  the other instance
    /// @returns true if @a other is not equal to *this, false otherwise
    constexpr bool operator!=(const Domain& other) const noexcept
    {
        return id() != other.id();
    }

protected:
    /// @brief Constructs a new instance with the given identifier.
    /// Identifiers are expected to be system-wide unique.
    /// @param id  the unique identifier
    constexpr explicit Domain(int id) noexcept : id_{id} {}

    /// @brief Destructor
    /// This dtor is non-virtual (and trivial) so that this class is a literal
    /// type. While we do have virtual functions, we never need polymorphic
    /// destruction.
    ~Domain() = default;

private:
    const int id_;
};

#if defined(__GNUC__)
// RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because the dtor cannot be virtual due to the constexpr constructor", false);
#pragma GCC diagnostic pop
#endif

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__DOMAIN_H_
