//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/swcdes.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SWCDES_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SWCDES_H_

#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"

/// @defgroup bosch_vrte_ucm_lib_swc__SwcDes
/// @ingroup bosch_vrte_ucm_lib_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @brief SwC description  class.
/// The class provides SwC general information.
class SwcDes
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__SwcDes, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__SwcDes, CTor2);
#endif

public:
    explicit SwcDes() = default;

    explicit SwcDes(fun::string&& typeapproval, fun::string&& license,
                    fun::string&& releasenotes, std::uint64_t&& size) noexcept;

    explicit SwcDes(const fun::string& typeapproval, const fun::string& license,
                    const fun::string& releasenotes,
                    std::uint64_t size) noexcept;

    SwcDes(SwcDes&&)      = default;
    SwcDes(SwcDes const&) = default;

    SwcDes& operator=(SwcDes&&)      = default;
    SwcDes& operator=(SwcDes const&) = default;

    ~SwcDes() = default;

    /// @brief Provides homologation information that may be specific
    /// for a given country.
    /// @returns fun::string type for typeapproval
    const fun::string& typeapproval() const noexcept;

    /// @brief Provides full text license of the enclosing SoftwareCluster.
    /// @returns fun::string type for license information.
    const fun::string& license() const noexcept;

    /// @brief Provides explanations of changes since the previous version.
    /// @returns fun::string type for releasenotes information.
    const fun::string& releasenotes() const noexcept;

    /// @brief Function provides SwC size.
    /// @returns std::uint64_t SwC size information.
    const std::uint64_t& size() const noexcept;

private:
    fun::string typeapproval_{};
    fun::string license_{};
    fun::string releasenotes_{};
    std::uint64_t size_{};
};

std::ostream& operator<<(std::ostream& os, const SwcDes& u);

inline const fun::string& SwcDes::typeapproval() const noexcept
{
    return typeapproval_;
}

inline const fun::string& SwcDes::license() const noexcept
{
    return license_;
}

inline const fun::string& SwcDes::releasenotes() const noexcept
{
    return releasenotes_;
}

inline const std::uint64_t& SwcDes::size() const noexcept
{
    return size_;
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SWCDES_H_
