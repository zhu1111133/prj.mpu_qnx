//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/stm/fg_entry.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023.
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_

#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/stm/fg_ident.h"
#include "ucm/lib/rte/stm/fg_state.h"
#include "ucm/lib/log/ref_logger.h"

/// @defgroup bosch_vrte_ucm_lib_rte_stm__FG_Entry__ut Function group entry
/// @ingroup bosch_vrte_ucm_lib_rte_stm__ut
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
    explicit FG_Entry(FG_Ident&& ident, FG_State&& state)
        : fsm_{FSM::kNak}
        , ident_(std::move(ident))
        , pstate_(state)
        , cstate_(state)
        , nstate_(std::move(state))
    {}

    FG_Entry(FG_Entry&&)      = default;
    FG_Entry(FG_Entry const&) = delete;

    FG_Entry& operator=(FG_Entry&&)      = default;
    FG_Entry& operator=(FG_Entry const&) = delete;

    ~FG_Entry() = default;

    const fun::string& name() const noexcept;

    const FG_Ident& ident() const noexcept;

    const fun::string& pstate() const noexcept;

    const fun::string& cstate() const noexcept;

    const fun::string& nstate() const noexcept;

    void req_change(FG_State&&) {}

    void ack_change() {}

    void nak_change() {}

    void clr_change() {}

    void clr_change(FG_State&&) {}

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

/// @}

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::stm::FG_Entry& entry) const noexcept
    {
        return std::hash<std::string>{}(entry.name().c_str());
    }
};

template <>
struct equal_to<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Entry& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Entry& rhs) const
    {
        return lhs == rhs;
    }
};

template <>
struct less<bosch::vrte::ucm::lib::rte::stm::FG_Entry>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Entry& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Entry& rhs) const
    {
        return lhs.name() < rhs.name();
    }
};
}  // namespace std

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_ENTRY_H_
