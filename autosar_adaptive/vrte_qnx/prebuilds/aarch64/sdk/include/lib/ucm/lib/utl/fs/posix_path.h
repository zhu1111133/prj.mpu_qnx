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

/// @file         ucm/lib/ppl/fs/posix_path.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl_fs

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_

#include <cstddef>
#include <utility>
#include <climits>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_utl_fs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {
namespace fs {

/// @brief Returns the filename component of the path.
/// Equivalent to relative_path().empty() ? path() : *--end().
const char* filename(const char* path) noexcept;

/// @class PosixPath posix_path.h ucm/lib/utl/fs/posix_path.h
/// @ingroup bosch_vrte_ucm_lib_utl_fs
/// @brief The class defines operations on a file system path.
/// The functionality implemented covers operations on a path itself, as a
/// string, without tying it to actual file system actions.
///
class PosixPath
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, trim0);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, trim1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, trim2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, trim3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, trim4);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, ctor1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, ctor2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, ctor3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node4);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node5);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, add_node6);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, del_node1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, del_node2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, del_node3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, del_node4);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, parent);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, filename1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, filename2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, extension1);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, extension2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, extension3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, operators);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, rst_icurr);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, c_str2);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, c_str3);
    FRIEND_TEST(TestUT__ucm_lib_utl_fs__PosixPath, freespc);
#endif

private:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is used at least once at another location
    constexpr static const char dirdelim{'/'};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is used at least once at another location
    constexpr static const char extdelim{'.'};
    constexpr static const std::size_t maxasize{std::size_t(PATH_MAX)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is used at least once at another location
    constexpr static const std::size_t maxpsize{maxasize - 1U};

    /// @brief Trim a path left and return a piece of it.
    /// @param[in] node Pointer to the node.
    /// @return std::get<0>: pointer to the trimmed node
    /// @return std::get<1>: size of the node, exluding '\0'
    /// @return std::get<2>: true if no error, false otherwise
    static std::tuple<const char*, std::size_t, bool>
    trim(const char* node) noexcept;

public:
    explicit PosixPath() noexcept;

    explicit PosixPath(const char* path) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PosixPath(PosixPath&&)      = default;
    PosixPath(const PosixPath&) = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PosixPath& operator=(PosixPath&&)      = default;
    PosixPath& operator=(const PosixPath&) = default;

    virtual ~PosixPath() = default;

    /// @brief Check if the path variable is empty.
    /// @returns true if the path variable is empty, false otherwise.
    bool empty() const noexcept;

    /// @brief Check if the path stored is an absolute path.
    /// @returns true if the path stored is an absolute path, false otherwise.
    bool absolute() const noexcept;

    /// @brief Check if the path stored is a relative path.
    /// @returns true if the path stored is a relative path, false otherwise.
    bool relative() const noexcept;

    /// @brief Get the current length of the stored path.
    /// @return The length of the store path.
    std::size_t length() const noexcept;

    /// @brief Get the space left in the underlying variable buffer.
    /// @returns The space left in the underlying variable buffer.
    std::size_t freespc() const noexcept;

    /// @brief Push path element(s) to the path variable.
    /// @returns true on success, false otherwise.
    bool add_node(const char* node) noexcept;

    /// @brief Pop the last path element from the path variable.
    /// @returns true if a node is popped
    /// @returns false if the path is empty.
    virtual bool del_node() noexcept;

    /// @brief Get the stored path as a constant string.
    /// @returns The stored path as a constant string.
    /// @note The method never returns nullptr
    const char* c_str() const noexcept;

    /// @brief Return the parent of the path (i.e. similar to dirname)
    /// @return Return a constructed path with the last element popped.
    PosixPath parent() const noexcept;

    /// @brief Get the filename stored.
    /// @return Return a pointer to the last '/' or to pbuff[0] if no '/' found.
    const char* filename() const noexcept;

    /// @brief Get the file extension.
    /// @return Return a pointer to the to the last '.' or nullptr if no '.'
    /// is found in the last node of the path.
    const char* extension() const noexcept;

protected:
    std::size_t get_icurr() const noexcept;

    void rst_icurr(std::size_t value) noexcept;

    const char* c_str(std::size_t pos) const noexcept;

private:
    std::size_t icurr_{0U};         ///< The last char in/sizeof pbuff_
    fun::vector<char> pbuff_{};     ///< Variable that holds the path
};

inline bool PosixPath::empty() const noexcept
{
    return icurr_ == 0U;
}

inline bool PosixPath::absolute() const noexcept
{
    return pbuff_[0U] == '/' ? true : false;
}

inline bool PosixPath::relative() const noexcept
{
    return not absolute();
}

inline std::size_t PosixPath::length() const noexcept
{
    return icurr_;
}

inline std::size_t PosixPath::freespc() const noexcept
{
    std::size_t res{0U};
    if (fun::sub_overflow(maxpsize, icurr_, &res)) {
        res = 0U;
    }
    return res;
}

inline const char* PosixPath::c_str() const noexcept
{
    return &pbuff_[0U];
}

inline std::size_t PosixPath::get_icurr() const noexcept
{
    return icurr_;
}

inline PosixPath operator/(PosixPath lhs, const char* rhs) noexcept
{
    lhs.add_node(rhs);
    return lhs;
}

inline PosixPath operator/(PosixPath lhs, const PosixPath& rhs) noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    return lhs / rhs.c_str();
}

inline PosixPath operator+(PosixPath lhs, const char* rhs) noexcept
{
    lhs.add_node(rhs);
    return lhs;
}

inline PosixPath operator+(PosixPath lhs, const PosixPath& rhs) noexcept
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

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_PATH_H_
