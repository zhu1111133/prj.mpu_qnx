// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/rte/sec/hash_ident.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_

#include <ostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/oslog.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @brief Identity of a security related item
///
class HashIdent final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashIdent, Simple);
    FRIEND_TEST(Test__ucm_lib_rte_sec__HashIdent, Overloads);
#endif

public:
    /// @brief Construct the Hash Identity object.
    /// @param [in] type Type of the Hash.
    explicit HashIdent(fun::string&& type) noexcept;

    /// @brief Construct the Hash Identity object.
    /// @param [in] type Type of the Hash.
    /// @param [in] binsize Binary size of the Hash.
    /// @note the text size is set to 2*binsize
    explicit HashIdent(fun::string&& type, std::size_t binsize) noexcept;

    /// @brief Construct the Hash Identity object.
    /// @param [in] type Type of the Hash.
    /// @param [in] binsize Binary size of the Hash.
    /// @param [in] txtsize Text size of the Hash.
    explicit HashIdent(fun::string&& type, std::size_t binsize,
                       std::size_t txtsize) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    HashIdent(HashIdent&&)      = default;
    HashIdent(HashIdent const&) = default;

    HashIdent& operator=(HashIdent&&)      = delete;
    HashIdent& operator=(HashIdent const&) = delete;

    ~HashIdent() = default;

    /// @brief Returns the type of the Hash to calculate.
    const fun::string& type() const noexcept;

    /// @brief Returns the BIN size of the Hash.
    std::size_t binsize() const noexcept;

    /// @brief Returns the TEXT size of the Hash.
    std::size_t txtsize() const noexcept;

private:
    fun::string type_;
    std::size_t binsize_;
    std::size_t txtsize_;  ///< The size of the TEXT hash digest without '\0'
};

inline const fun::string& HashIdent::type() const noexcept
{
    return type_;
}

inline size_t HashIdent::binsize() const noexcept
{
    return binsize_;
}

inline size_t HashIdent::txtsize() const noexcept
{
    return txtsize_;
}

inline bool operator==(const HashIdent& lhs, const HashIdent& rhs)
{
    return lhs.type() == rhs.type();
}

inline bool operator!=(const HashIdent& lhs, const HashIdent& rhs)
{
    return !(lhs == rhs);
}

inline bool operator<(const HashIdent& lhs, const HashIdent& rhs)
{
    return lhs.type() < rhs.type();
}

std::ostream& operator<<(std::ostream& os, const HashIdent& ident) noexcept;

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::sec::HashIdent& ident) const noexcept
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        return std::hash<std::string>{}(ident.type().c_str());
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] This is template specialization of `equal_to` function object for ucm::lib::rte::sec::HashIdent class
struct equal_to<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::sec::HashIdent& lhs,
                    const bosch::vrte::ucm::lib::rte::sec::HashIdent& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] This is template specialization of `less` function object for ucm::lib::rte::sec::HashIdent class
struct less<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::sec::HashIdent& lhs,
                    const bosch::vrte::ucm::lib::rte::sec::HashIdent& rhs) const
    {
        return lhs < rhs;
    }
};
}  // namespace std

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_
