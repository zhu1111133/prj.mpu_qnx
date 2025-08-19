// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/swc/version.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class Version final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor4);
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor5);
    FRIEND_TEST(Test_ucm_lib_swc__Version, CTor6);
    FRIEND_TEST(Test_ucm_lib_swc__Version, Validate);
    FRIEND_TEST(Test_ucm_lib_swc__Version, FromToken);
    FRIEND_TEST(Test_ucm_lib_swc__Version, ToString);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorEq);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorGt);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorLt);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorGe);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorLe);
    FRIEND_TEST(Test_ucm_lib_swc__Version, OperatorNe);
#endif

public:
    /// @brief Construct a Version object with default values for version (0.0.0)
    explicit Version() noexcept;

    /// @brief Construct a Version object from a token string, version is set to 0.0.0 if the string is invalid
    /// @param[in] token A string of Version token.
    explicit Version(fun::string&& token) noexcept;

    /// @brief Construct a Version object from a token string, version is set to 0.0.0 if the string is invalid
    /// @param[in] token A string of Version token.
    explicit Version(const fun::string& token) noexcept;

    Version(Version&&)      = default;
    Version(Version const&) = default;

    Version& operator=(Version&&)      = default;
    Version& operator=(Version const&) = default;

    virtual ~Version() = default;

    /// @brief Validate if a string is a valid version string.
    /// @param[in] token A string of Version token.
    /// @return true if version string is valid, false if not
    static bool validate(const fun::string& token) noexcept;

    /// @brief Get the Token.
    /// @return string form of version (major.minor.patch)
    const fun::string& get_token() const noexcept;

    /// @brief Get the Token with version and additional labels for pre-release version
    /// @return string form of version (major.minor.patch+extension)
    const fun::string& get_token_ext() const noexcept;

    /// @brief Get the Major version number
    /// @return major A long datatyped major version number.
    const unsigned long& get_major() const noexcept;

    /// @brief Get the Minor version number
    /// @return major A long datatyped minor version number.
    const unsigned long& get_minor() const noexcept;

    /// @brief Get the Patch version number
    /// @return major A long datatyped patch version number.
    const unsigned long& get_patch() const noexcept;

    bool valid() const noexcept;

private:
    fun::string token_{"0.0.0"};
    fun::string token_ext_{"0.0.0"};  // version with additional labels
    unsigned long major_{0UL};
    unsigned long minor_{0UL};
    unsigned long patch_{0UL};
    bool valid_{false};

    /// @brief Create Version object from a Version string.
    /// @param[in] token A Version string.
    bool from_token(const fun::string& token) noexcept;

    /// @brief Convert the Version object to string.
    /// @param[in] major Major version number.
    /// @param[in] minor Minor version number.
    /// @param[in] patch Patch version number.
    /// @return ara::core::String Version string.
    static fun::string to_string(unsigned long major, unsigned long minor,
                                 unsigned long patch) noexcept;
};

std::ostream& operator<<(std::ostream& os, const Version& ver) noexcept;
bool operator<(const Version& lhs, const Version& rhs) noexcept;
bool operator>(const Version& lhs, const Version& rhs) noexcept;
bool operator<=(const Version& lhs, const Version& rhs) noexcept;
bool operator>=(const Version& lhs, const Version& rhs) noexcept;
bool operator==(const Version& lhs, const Version& rhs) noexcept;
bool operator!=(const Version& lhs, const Version& rhs) noexcept;

inline const fun::string& Version::get_token() const noexcept
{
    return token_;
}

inline const fun::string& Version::get_token_ext() const noexcept
{
    return token_ext_;
}

inline const unsigned long& Version::get_major() const noexcept
{
    return major_;
}

inline const unsigned long& Version::get_minor() const noexcept
{
    return minor_;
}

inline const unsigned long& Version::get_patch() const noexcept
{
    return patch_;
}

inline bool Version::valid() const noexcept
{
    return valid_;
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_
