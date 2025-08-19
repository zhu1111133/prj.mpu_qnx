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
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @brief SwC description  class.
/// The class provides SwC general information.
class SwcDes : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__SwcDes, CTor1);
#endif

public:
    explicit SwcDes() = default;

    explicit SwcDes(
        fun::string&&, fun::string&&, fun::string&&,
        std::uint64_t&&) noexcept(std::
                                      is_nothrow_move_constructible<
                                          fun::string>::value &&
                                  std::is_nothrow_move_constructible<
                                      fun::string>::value &&
                                  std::is_nothrow_move_constructible<
                                      fun::string>::value &&
                                  std::is_nothrow_move_constructible<
                                      std::uint64_t>::value)
    {}

    explicit SwcDes(const fun::string&, const fun::string&, const fun::string&,
                    std::uint64_t) noexcept(std::
                                                is_nothrow_move_constructible<
                                                    fun::string>::value &&
                                            std::is_nothrow_move_constructible<
                                                fun::string>::value &&
                                            std::is_nothrow_move_constructible<
                                                fun::string>::value &&
                                            std::is_nothrow_move_constructible<
                                                std::uint64_t>::value)
    {}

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
};

inline const fun::string& SwcDes::typeapproval() const noexcept
{
    return pop<fun::string const&>();
}

inline const fun::string& SwcDes::license() const noexcept
{
    return pop<fun::string const&>();
}

inline const fun::string& SwcDes::releasenotes() const noexcept
{
    return pop<fun::string const&>();
}

inline const std::uint64_t& SwcDes::size() const noexcept
{
    return pop<std::uint64_t const&>();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SWCDES_H_
