// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/ppl/fs/root_path.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl_fs

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_

#include <array>
#include <cstddef>
#include <utility>
#include <climits>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/fs/posix_path.h"

/// @addtogroup bosch_vrte_ucm_lib_utl_fs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

/// @class RootPath root_path.h ucm/lib/utl/fs/root_path.h
/// @ingroup bosch_vrte_ucm_lib_utl_fs
/// @brief The class changes the semantics of RootPath, allowing for operations
/// with a path "root".
///
class RootPath : public PosixPath
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, ctor1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, ctor2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, del_node1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, del_node2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, get_root);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, get_relpath1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, get_relpath2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, get_relpath3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__RootPath, operators);
#endif

public:
    explicit RootPath() noexcept;

    explicit RootPath(const char* path) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    RootPath(RootPath&&)      = default;
    RootPath(const RootPath&) = default;

    // RULECHECKER_comment(2, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    RootPath& operator=(RootPath&&)      = default;
    RootPath& operator=(const RootPath&) = default;

    ~RootPath() = default;

    /// @brief Pop the last path element from the path variable.
    /// The method checks if PosixPath::icurr_ will not become
    /// less that iroot_.
    /// @returns true if a node is popped
    /// @returns false if the path is empty.
    bool del_node() noexcept override;

    /// @brief Set iroot_ == PosixPath::icurr_.
    void set_root() noexcept;

    /// @brief Set PosixPath::icurr_ == iroot_.
    void rst_path() noexcept;

    /// @brief Return the stored root path as object.
    RootPath get_root() const noexcept;

    /// @brief Get the relative path for this root
    const char* get_relpath() const noexcept;

private:
    std::size_t iroot_{0U};
};

inline void RootPath::set_root() noexcept
{
    iroot_ = get_icurr();
}

inline void RootPath::rst_path() noexcept
{
    rst_icurr(iroot_);
}

inline RootPath operator/(RootPath lhs, const char* rhs) noexcept
{
    lhs.add_node(rhs);
    return lhs;
}

inline RootPath operator/(RootPath lhs, const RootPath& rhs) noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    return lhs / rhs.c_str();
}

inline RootPath operator+(RootPath lhs, const char* rhs) noexcept
{
    lhs.add_node(rhs);
    return lhs;
}

inline RootPath operator+(RootPath lhs, const RootPath& rhs) noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    return lhs / rhs.c_str();
}

}  // namespace fs
}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__ROOT_PATH_H_
