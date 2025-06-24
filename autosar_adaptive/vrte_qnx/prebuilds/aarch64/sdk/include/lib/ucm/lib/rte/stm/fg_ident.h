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

/// @file         ucm/lib/rte/stm/fg_ident.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_stm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/log/ref_logger.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

/// @brief Identity of a function group.
///
/// The class represents a unique identification of a function group (FG).
/// At the moment a unique string is designated to serve as unique identifier
/// for function group. In future this could change and the new type should be
/// transformed to a fun::string name by the constructor.
class FG_Ident final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_stm__FG_Ident, CTor);
    FRIEND_TEST(Test__ucm_vrte_stm__FG_Ident, Compare);
#endif

public:
    /// @brief Construct the FG Identity object.
    FG_Ident(fun::string&& value);

    /// @brief Construct the FG Identity object.
    FG_Ident(const fun::string& value);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    FG_Ident(FG_Ident&&)      = default;
    FG_Ident(FG_Ident const&) = default;

    FG_Ident& operator=(FG_Ident&&)      = delete;
    FG_Ident& operator=(FG_Ident const&) = delete;

    ~FG_Ident() = default;

    /// @brief Read accessor for the identity name.
    const fun::string& name() const noexcept;

private:
    fun::string name_;
};

inline const fun::string& FG_Ident::name() const noexcept
{
    return name_;
}

inline bool operator==(const FG_Ident& lhs, const FG_Ident& rhs)
{
    return lhs.name() == rhs.name();
}

inline bool operator!=(const FG_Ident& lhs, const FG_Ident& rhs)
{
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const FG_Ident& ident) noexcept;

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::stm::FG_Ident& ident) const noexcept
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        return std::hash<std::string>{}(std::string{ident.name().c_str()});
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct equal_to<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Ident& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Ident& rhs) const
    {
        return lhs.name() == rhs.name();
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct less<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Ident& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Ident& rhs) const
    {
        return lhs.name() < rhs.name();
    }
};
}  // namespace std

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_
