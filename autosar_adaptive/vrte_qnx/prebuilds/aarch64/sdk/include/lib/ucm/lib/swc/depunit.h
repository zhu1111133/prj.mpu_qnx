//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/depunit.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPUNIT_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPUNIT_H_

#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/version.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class DepUnit
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__DepUnit, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__DepUnit, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__DepUnit, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc__DepUnit, CTor4);
    FRIEND_TEST(Test_ucm_lib_swc__DepUnit, CTor5);
#endif

public:
    explicit DepUnit() = default;

    explicit DepUnit(fun::string&& name, Version&& version) noexcept;

    explicit DepUnit(const fun::string& name, const Version& version) noexcept;

    explicit DepUnit(const fun::string& name,
                     const fun::string& version) noexcept;

    explicit DepUnit(fun::string&& name, fun::string&& version) noexcept;

    DepUnit(DepUnit&&)      = default;
    DepUnit(DepUnit const&) = default;

    DepUnit& operator=(DepUnit&&)      = default;
    DepUnit& operator=(DepUnit const&) = default;

    ~DepUnit() = default;

    /// @brief Get the SWName of the Unit.
    /// @return A String containing the SWName.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version of the Unit.
    /// @return A Version object.
    const Version& version() const noexcept;

    /// @brief Get the Version of the Unit as a string .
    /// @return A String containing the Version.
    const fun::string& version_str() const noexcept;

private:
    fun::string swname_{};
    Version version_{};
};

std::ostream& operator<<(std::ostream& os, const DepUnit& u);

inline const fun::string& DepUnit::swname() const noexcept
{
    return swname_;
}

inline const Version& DepUnit::version() const noexcept
{
    return version_;
}

inline const fun::string& DepUnit::version_str() const noexcept
{
    return version_.get_token();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__DEPUNIT_H_
