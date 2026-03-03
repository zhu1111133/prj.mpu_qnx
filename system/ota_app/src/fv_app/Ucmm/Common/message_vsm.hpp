

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Common/messagevsm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEVSM_HPP
#define MESSAGEVSM_HPP
#include "message.hpp"
#include "messageinfo.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2524, 2659 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2659 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// #include <ara/core/error_code.h> /*PRQA S 1012 ++*/
// #include <ara/core/result.h> /*PRQA S 1012 ++*/
// #include <ara/ara_ucm_ucmm_includes.h> /*PRQA S 1012 ++*/

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
class MessageVsm : public Message
{
public:
    /// Parameterized constructor.
    explicit MessageVsm(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

/// Vsm VsmSafetyState req MessageVsm
class VsmSafetyStateReq : public MessageVsm /*PRQA S 0204 EOF*/
{
public:
    /// Parameterized constructor.
    explicit VsmSafetyStateReq(ARATypes::SafetyStatesVectorType&& SafetyState)
        : MessageVsm{MessageInfo(MsgType::kPrcReq, MsgId::kVsmSafetyState)}
        , m_safetyStates(std::move(SafetyState))
    {
    }

    /// \brief Getter for the safety states
    ///
    /// \return the safety states
    ARATypes::SafetyStatesVectorType getSafetyStates() const
    {
        return m_safetyStates;
    }

private:
    ARATypes::SafetyStatesVectorType m_safetyStates;  /// parameter that holds the safety states
};

///  Vsm VsmSafetyStateRes res MessageVsm
class VsmSafetyStateRes : public MessageVsm
{
public:
    /// Parameterized constructor.
    VsmSafetyStateRes()
        : MessageVsm{MessageInfo(MsgType::kPrcRes, MsgId::kVsmSafetyState)}
    {
    }
};

/// Vsm VsmVehicleCheck req MessageVsm
class VsmVehicleCheckReq : public MessageVsm
{
public:
    /// Parameterized constructor.
    explicit VsmVehicleCheckReq(bool VehicleCheckResolution)
        : MessageVsm{MessageInfo(MsgType::kPrcReq, MsgId::kVsmVehicleCheck)}
        , m_resolution{VehicleCheckResolution}
    {
    }

    /// \brief Getter for the resolution of the vehicle check
    ///
    /// \return the resolution of the vehicle check
    bool getVehicleCheckResolution() const
    {
        return m_resolution;
    }

private:
    bool m_resolution;  /// parameter that holds the resolution of the vehicle check
};

///  Vsm VsmVehicleCheckRes res MessageVsm
class VsmVehicleCheckRes : public MessageVsm
{
public:
    /// Parameterized constructor.
    VsmVehicleCheckRes()
        : MessageVsm{MessageInfo(MsgType::kPrcRes, MsgId::kVsmVehicleCheck)}
    {
    }
};

/// Vsm:: SafetyConditions MessageVsm
class VsmSafetyConditionsReq : public MessageVsm
{
public:
    /// Parameterized constructor.
    explicit VsmSafetyConditionsReq(ARATypes::SafetyConditionsVectorType&& safety_conditions)
        : MessageVsm{MessageInfo(MsgType::kPrcReq, MsgId::kVsmSafetyConditions)}
        , m_safetyConditions(std::move(safety_conditions))
    {
    }

    /// \brief Getter for the actual state of the safety conditions
    ///
    /// \return the actual state of the safety conditions
    ARATypes::SafetyConditionsVectorType getSafetyConditions() const
    {
        return m_safetyConditions;
    }

private:
    ARATypes::SafetyConditionsVectorType m_safetyConditions;  /// variable that holds information about the actual state of the safety conditions
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEVSM_HPP
