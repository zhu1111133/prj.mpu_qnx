

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Common/messagefun.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEFUN_HPP
#define MESSAGEFUN_HPP

#include "message.hpp"
#include "messageinfo.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2524, 2659 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2659 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

class MessageFunc : public Message
{
public:
    explicit MessageFunc(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }

    /// Copy Semantics
    MessageFunc(const MessageFunc&) = default;
    /// Move Semantics
    MessageFunc(MessageFunc&& that) noexcept = delete;
    /// Copy Semantics
    MessageFunc& operator=(const MessageFunc& that) = default;
    /// Move Semantics
    MessageFunc& operator=(MessageFunc&&) = delete;
    ~MessageFunc() override = default; /*PRQA S 0204 EOF*/
};

class FuncStartVehiclePackageRes : public MessageFunc
{
public:
    FuncStartVehiclePackageRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartVehiclePackage)}
    {
    }
    ~FuncStartVehiclePackageRes() override = default;
};

/// \brief Internal:: CampaignCmpVp ind message
class CampaignCmpVpInd : public Message
{
public:
    CampaignCmpVpInd()
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kCampaignCmpVp)}
    {
    }
    /// Copy constructor.
    CampaignCmpVpInd(const CampaignCmpVpInd&) = delete;
    /// Move constructor.
    CampaignCmpVpInd(CampaignCmpVpInd&&) = delete;
    /// Copy assignment.
    CampaignCmpVpInd& operator=(const CampaignCmpVpInd&) = delete;
    /// Move assignment.
    CampaignCmpVpInd& operator=(CampaignCmpVpInd&&) = delete;
    /// Default destructor
    ~CampaignCmpVpInd() override = default;
};

/// \brief Internal:: DeleteVpDoVp ind message
class DeleteVpDoInd : public Message
{
public:
    DeleteVpDoInd()
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kDeleteVpDo)}
    {
    }
    /// Copy constructor.
    DeleteVpDoInd(const DeleteVpDoInd&) = delete;
    /// Move constructor.
    DeleteVpDoInd(DeleteVpDoInd&&) = delete;
    /// Copy assignment.
    DeleteVpDoInd& operator=(const DeleteVpDoInd&) = delete;
    /// Move assignment.
    DeleteVpDoInd& operator=(DeleteVpDoInd&&) = delete;
    /// Default destructor
    ~DeleteVpDoInd() override = default;
};

/// \brief Internal:: DeleteVpDoVp ind message
class CheckVPackageInd : public Message
{
public:
    explicit CheckVPackageInd(UInt64 expectedBytes, UInt64 receivedBytes, UInt64 expectedBlock)
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kCheckVPackage)}
        , m_expectedBytes{expectedBytes}
        , m_receivedBytes{receivedBytes}
        , m_expectedBlock{expectedBlock}
    {
    }
    /// Copy constructor.
    CheckVPackageInd(const CheckVPackageInd&) = delete;
    /// Move constructor.
    CheckVPackageInd(CheckVPackageInd&&) = delete;
    /// Copy assignment.
    CheckVPackageInd& operator=(const CheckVPackageInd&) = delete;
    /// Move assignment.
    CheckVPackageInd& operator=(CheckVPackageInd&&) = delete;
    /// Default destructor
    ~CheckVPackageInd() override = default;

    UInt64 getExpectedBytes() const
    {
        return m_expectedBytes;
    }
    UInt64 getReceivedBytes() const
    {
        return m_receivedBytes;
    }
    UInt64 getExpectedBlock() const
    {
        return m_expectedBlock;
    }

private:
    UInt64 m_expectedBytes;
    UInt64 m_receivedBytes;
    UInt64 m_expectedBlock;
};

/// \brief Internal:: CancelAsRevert ind message
class CancelAsRevertInd : public Message
{
public:
    CancelAsRevertInd()
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kCancelAsRevert)}
    {
    }
    /// Copy constructor.
    CancelAsRevertInd(const CancelAsRevertInd&) = delete;
    /// Move constructor.
    CancelAsRevertInd(CancelAsRevertInd&&) = delete;
    /// Copy assignment.
    CancelAsRevertInd& operator=(const CancelAsRevertInd&) = delete;
    /// Move assignment.
    CancelAsRevertInd& operator=(CancelAsRevertInd&&) = delete;
    /// Default destructor
    ~CancelAsRevertInd() override = default;
};

/// \brief Internal:: CancelAsRollback ind message
class CancelAsRollbackInd : public Message
{
public:
    explicit CancelAsRollbackInd(bool cancelRequired)
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kCancelAsRollback)}
        , m_cancelRequired{cancelRequired}
    {
    }
    /// Copy constructor.
    CancelAsRollbackInd(const CancelAsRollbackInd&) = delete;
    /// Move constructor.
    CancelAsRollbackInd(CancelAsRollbackInd&&) = delete;
    /// Copy assignment.
    CancelAsRollbackInd& operator=(const CancelAsRollbackInd&) = delete;
    /// Move assignment.
    CancelAsRollbackInd& operator=(CancelAsRollbackInd&&) = delete;
    /// Default destructor
    ~CancelAsRollbackInd() override = default;

    /// \brief Getter to indicate whether Cancel is required
    ///
    /// \return True in case Cancel is required; false if not
    bool GetCancelRequired() const
    {
        return m_cancelRequired;
    }

private:
    bool m_cancelRequired;  /// variable that indicates if Cancel is required or not
};

/// \brief Internal:: AllStepDone ind message
class AllStepDoneInd : public Message
{
public:
    explicit AllStepDoneInd(bool activating)
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kAllStepDone)}
        , m_activating{activating}
    {
    }
    /// Copy constructor.
    AllStepDoneInd(const AllStepDoneInd&) = delete;
    /// Move constructor.
    AllStepDoneInd(AllStepDoneInd&&) = delete;
    /// Copy assignment.
    AllStepDoneInd& operator=(const AllStepDoneInd&) = delete;
    /// Move assignment.
    AllStepDoneInd& operator=(AllStepDoneInd&&) = delete;
    /// Default destructor
    ~AllStepDoneInd() override = default;

    /// \brief Getter to indicate whether the state is still Activating or not
    ///
    /// \return True in case of Activating state; false if not
    bool GetActivating() const
    {
        return m_activating;
    }

private:
    bool m_activating;  /// variable that indicates if the state is still Activating or done
};

/// \brief Internal:: ActivateDone ind message
class ActivateDoneInd : public Message
{
public:
    ActivateDoneInd()
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kActivateDone)}
    {
    }
    /// Copy constructor.
    ActivateDoneInd(const ActivateDoneInd&) = delete;
    /// Move constructor.
    ActivateDoneInd(ActivateDoneInd&&) = delete;
    /// Copy assignment.
    ActivateDoneInd& operator=(const ActivateDoneInd&) = delete;
    /// Move assignment.
    ActivateDoneInd& operator=(ActivateDoneInd&&) = delete;
    /// Default destructor
    ~ActivateDoneInd() override = default;
};

/// \brief Internal:: VehicleCheckDone ind message
class VehicleCheckDoneInd : public Message
{
public:
    explicit VehicleCheckDoneInd(bool checkResult)
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kVehicleCheckDone)}
        , m_checkResult{checkResult}
    {
    }
    /// Copy constructor.
    VehicleCheckDoneInd(const VehicleCheckDoneInd&) = delete;
    /// Move constructor.
    VehicleCheckDoneInd(VehicleCheckDoneInd&&) = delete;
    /// Copy assignment.
    VehicleCheckDoneInd& operator=(const VehicleCheckDoneInd&) = delete;
    /// Move assignment.
    VehicleCheckDoneInd& operator=(VehicleCheckDoneInd&&) = delete;
    /// Default destructor
    ~VehicleCheckDoneInd() override = default;

    /// \brief Getter to indicate whether the Vehicle check has been done or not
    ///
    /// \return True in case of successful Vehicle check; false if not
    bool getCheckResult() const
    {
        return m_checkResult;
    }

private:
    bool m_checkResult;  /// variable that indicates if the check of the Vehicle is done
};

/// \brief Internal:: RollbackDone ind message
class RollbackDoneInd : public Message
{
public:
    explicit RollbackDoneInd(bool checkResult)
        : Message{MessageInfo(MsgType::kEvtInd, MsgId::kRollbackDone)}
        , m_checkResult{checkResult}
    {
    }
    /// Copy constructor.
    RollbackDoneInd(const RollbackDoneInd&) = delete;
    /// Move constructor.
    RollbackDoneInd(RollbackDoneInd&&) = delete;
    /// Copy assignment.
    RollbackDoneInd& operator=(const RollbackDoneInd&) = delete;
    /// Move assignment.
    RollbackDoneInd& operator=(RollbackDoneInd&&) = delete;
    /// Default destructor
    ~RollbackDoneInd() override = default;

    /// \brief Getter to indicate whether the Rollback has been done or not
    ///
    /// \return True in case of successful Rollback; false if not
    bool getCheckResult() const
    {
        return m_checkResult;
    }

private:
    bool m_checkResult;  /// variable that indicates if the rollback is done
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
