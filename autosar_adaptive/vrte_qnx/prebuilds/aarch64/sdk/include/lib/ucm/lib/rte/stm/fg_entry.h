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

/// @file         ucm/lib/rte/stm/fg_entry.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_stm

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/rte/stm/fg_ident.h"
#include "ucm/lib/rte/stm/fg_state.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_stm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

/// @brief Function Group entry.
///
/// The class represents a FG, composed of its identity together with its
/// previous, current and next states. A simple FSM is supported as well, to
/// show the progress of a FG state change.
class FG_Entry final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_stm__FG_Entry, CTor);
    FRIEND_TEST(Test__ucm_lib_stm__FG_Entry, Change);
    FRIEND_TEST(Test__ucm_lib_stm__FG_Entry, Operator);
#endif

public:
    /// @brief Simple FSM for change phases of a FG state
    enum class FSM : unsigned
    {
        kReq,  ///< State change in progress cstate_ != nstate_
        kAck,  ///< State acknowledged i.e. cstate_ == nstate_
        kNak   ///< State change failed cstate_ != nstate_
    };

    /// @brief Construct a FG_Entry object.
    /// @param ident Identity of the FG
    /// @param state Initial state of the FG
    explicit FG_Entry(FG_Ident&& ident, FG_State&& state);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    FG_Entry(FG_Entry&&)      = default;
    FG_Entry(FG_Entry const&) = delete;

    FG_Entry& operator=(FG_Entry&&)      = delete;
    FG_Entry& operator=(FG_Entry const&) = delete;

    ~FG_Entry() = default;

    /// @brief Getter for the FunctionGroup ident.name()
    const fun::string& name() const noexcept;

    /// @brief Getter for the FunctionGroup ident.
    const FG_Ident& ident() const noexcept;

    /// @brief Getter for the previous state value
    const fun::string& pstate() const noexcept;

    /// @brief Getter for the current state value
    const fun::string& cstate() const noexcept;

    /// @brief Getter for the next state value
    const fun::string& nstate() const noexcept;

    /// @brief Begin state update.
    ///
    /// state nstate_ = state
    /// fsm_ = FSM::kReq
    void req_change(FG_State&& state);

    /// @brief Acknowledge state update.
    ///
    /// pstate_ = cstate_
    /// cstate_ = nstate_,
    /// fsm_ = FSM::kAck
    void ack_change();

    /// @brief Reject state update.
    ///
    /// fsm_ = FSM::kNak
    void nak_change();

    /// @brief Clear state update.
    ///
    /// nstate_ = cstate_
    /// fsm_ = FSM::kAck
    void clr_change();

    /// @brief Clear state update.
    ///
    /// nstate_ = cstate_ = state
    /// fsm_ = FSM::kAck
    void clr_change(FG_State&& state);

private:
    FSM fsm_;          ///< Result of the state change
    FG_Ident ident_;   ///< Identity of the FG entry
    FG_State pstate_;  ///< Previous state
    FG_State cstate_;  ///< Current state
    FG_State nstate_;  ///< Next state (i.e. requested)
};

inline const fun::string& FG_Entry::name() const noexcept
{
    return ident_.name();
}

inline const FG_Ident& FG_Entry::ident() const noexcept
{
    return ident_;
}

inline const fun::string& FG_Entry::pstate() const noexcept
{
    return pstate_.value();
}

inline const fun::string& FG_Entry::cstate() const noexcept
{
    return cstate_.value();
}

inline const fun::string& FG_Entry::nstate() const noexcept
{
    return nstate_.value();
}

inline bool operator==(const FG_Entry& lhs, const FG_Entry& rhs)
{
    return lhs.ident() == rhs.ident();
}

inline bool operator!=(const FG_Entry& lhs, const FG_Entry& rhs)
{
    return !(lhs == rhs);
}

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::stm::FG_Entry& entry) const noexcept
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        return std::hash<std::string>{}(std::string{entry.name().c_str()});
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct equal_to<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Entry& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Entry& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct less<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Entry& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Entry& rhs) const
    {
        return lhs.name() < rhs.name();
    }
};
}  // namespace std

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_
