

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

/// @file         src/app/Ucmm/Common/messagevda.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEVDA_HPP
#define MESSAGEVDA_HPP
#include "message.hpp"
#include "messageinfo.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2524, 2659, 2966 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2966 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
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
/// Vpm:: base class
class MessageVda : public Message
{
public:
    /// Parameterized constructor.
    explicit MessageVda(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

/// Vda VdaCancelCampaignReq req MessageVda
class VdaCancelCampaignReq : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaCancelCampaignReq(bool DisableCampaign)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaCancelCampaign)}
        , m_disable_campaign{DisableCampaign}
    {
    }

    /// \brief Getter for the status of the disable
    ///
    /// \return the state of the disable
    bool GetDisableStatus() const
    {
        return m_disable_campaign;
    }

private:
    bool m_disable_campaign;  /// variable for the state of the disable
};

///  Vda VdaCancelCampaignRes res MessageVda
class VdaCancelCampaignRes : public MessageVda
{
public:
    /// Parameterized constructor.
    VdaCancelCampaignRes()
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaCancelCampaign)}
    {
    }
};

/// Vda VdaAllowCampaignReq req MessageVda
class VdaAllowCampaignReq : public MessageVda
{
public:
    /// Parameterized constructor.
    VdaAllowCampaignReq()
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaAllowCampaign)}
    {
    }
};

///  Vda VdaAllowCampaignRes res MessageVda
class VdaAllowCampaignRes : public MessageVda
{
public:
    /// Parameterized constructor.
    VdaAllowCampaignRes()
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaAllowCampaign)}
    {
    }
};

/// Vda VdaDriverApprovalReq req MessageVda
class VdaDriverApprovalReq : public MessageVda /*PRQA S 0204 EOF*/
{
public:
    /// Parameterized constructor.
    explicit VdaDriverApprovalReq(bool Approval, ARATypes::SafetyStatesVectorType&& SafetyStates)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaDriverApproval)}
        , m_approval{Approval}
        , m_safetyStates(std::move(SafetyStates))
    {
    }

    /// \brief Getter for the status of the approval
    ///
    /// \return the state of the approval
    bool GetApprovalStatus() const
    {
        return m_approval;
    }

    /// \brief Getter for the states of the safety
    ///
    /// \return the states of the safety
    ARATypes::SafetyStatesVectorType getSafetyStates() const
    {
        return m_safetyStates;
    }

private:
    bool m_approval;                                  /// variable for the state of the approval
    ARATypes::SafetyStatesVectorType m_safetyStates;  /// variable for the states of the safety
};

/// Vda VdaDriverApprovalRes res MessageVda
class VdaDriverApprovalRes : public MessageVda
{
public:
    /// Parameterized constructor.
    VdaDriverApprovalRes()
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaDriverApproval)}
    {
    }
};

///  Vda VdaGetCampaignHistoryReq req MessageVda
class VdaGetCampaignHistoryReq : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetCampaignHistoryReq(std::uint64_t timestampGE, std::uint64_t timestampLT)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaGetCampaignHistory)}
        , m_timestampGE{timestampGE}
        , m_timestampLT{timestampLT}
    {
    }

    /// \brief Getter for the GE time format
    ///
    /// \return GE timestamp
    std::uint64_t getTimestampGE() const
    {
        return m_timestampGE;
    }

    /// \brief Getter for the LT time format
    ///
    /// \return LT timestamp
    std::uint64_t getTimestampLT() const
    {
        return m_timestampLT;
    }

private:
    std::uint64_t m_timestampGE;  /// variable that holds the GE timestamp
    std::uint64_t m_timestampLT;  /// variable that holds the LT timestamp
};

///  Vda VdaGetCampaignHistoryRes res MessageVda
class VdaGetCampaignHistoryRes : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetCampaignHistoryRes(ARATypes::CampaignHistoryType&& history)
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaGetCampaignHistory)}
        /* PRQA S 2966 EOF #RB_DEVIATION_PJ-W3_dataflow_2966 */
        , m_history{std::move(history)}
    {
    }

    /// \brief Getter method to retrieve all actions that have been performed by UCM Master
    ///
    /// \return the history of all actions that have been performed by UCM Master
    ARATypes::CampaignHistoryType getHistory() const
    {
        return m_history;
    }

private:
    ARATypes::CampaignHistoryType m_history;  /// variable for history of all actions that have been performed by UCM Master
};

///  Vda VdaGetSwClusterDescriptionReq req MessageVda
class VdaGetSwClusterDescriptionReq : public MessageVda
{
public:
    /// Default constructor.
    VdaGetSwClusterDescriptionReq()
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaGetSwClusterDescription)}
    {
    }
};

///  Vda VdaGetSwClusterDescriptionRes res MessageVda
class VdaGetSwClusterDescriptionRes : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetSwClusterDescriptionRes(ARATypes::SwDescVectorType&& Clusters)
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaGetSwClusterDescription)}
        , m_clusters(std::move(Clusters))
    {
    }

    /// \brief Getter for the software clusters
    ///
    /// \return the software clusters
    ARATypes::SwDescVectorType getSwInfo() const
    {
        return m_clusters;
    }

private:
    ARATypes::SwDescVectorType m_clusters;  /// variable that holds the software clusters
};

///  Vda VdaGetSwPackageDescriptionReq req MessageVda
class VdaGetSwPackageDescriptionReq : public MessageVda
{
public:
    /// Default constructor.
    VdaGetSwPackageDescriptionReq()
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaGetSwPackageDescription)}
    {
    }
};

///  Vda VdaGetSwPackageDescriptionRes res MessageVda
class VdaGetSwPackageDescriptionRes : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetSwPackageDescriptionRes(ARATypes::SwDescVectorType&& Packages)
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaGetSwPackageDescription)}
        , m_packages(std::move(Packages))
    {
    }

    /// \brief Getter for the software packages
    ///
    /// \return the software packages
    ARATypes::SwDescVectorType getSwInfo() const
    {
        return m_packages;
    }

private:
    ARATypes::SwDescVectorType m_packages;  /// variable that holds the software packages
};

///  Vda GetSwTransferProgress req MessageVda
class VdaGetSwTransferProgressReq : public MessageVda
{
public:
    /// Default constructor.
    VdaGetSwTransferProgressReq()
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaGetSwTransferProgress)}
    {
    }
};

///  Vda GetSwTransferProgress res MessageVda
class VdaGetSwTransferProgressRes : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetSwTransferProgressRes(std::uint8_t progress)
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaGetSwTransferProgress)}
        , m_progress{progress}
    {
    }

    /// \brief Getter for the progress
    ///
    /// \return the progress
    std::uint8_t getProgress() const
    {
        return m_progress;
    }

private:
    const std::uint8_t m_progress;  /// progress of the transfer of the software package
};

///  Vda GetSwProcessProgress req MessageVda
class VdaGetSwProcessProgressReq : public MessageVda
{
public:
    /// Default constructor.
    VdaGetSwProcessProgressReq()
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaGetSwProcessProgress)}
    {
    }
};

///  Vda GetSwProcessProgress res MessageVda
class VdaGetSwProcessProgressRes : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaGetSwProcessProgressRes(std::uint8_t progress)
        : MessageVda{MessageInfo(MsgType::kPrcRes, MsgId::kVdaGetSwProcessProgress)}
        , m_progress{progress}
    {
    }

    /// \brief Getter for the progress
    ///
    /// \return the progress
    std::uint8_t getProgress() const
    {
        return m_progress;
    }

private:
    const std::uint8_t m_progress;  /// progress of the transfer of the software package
};

// Field
/// Vda:: VdaApprovalRequiredReq MessageVda
class VdaApprovalRequiredReq : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaApprovalRequiredReq(bool ApprovalRequiredFlag)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaApprovalRequired)}
        , m_approvalRequiredFlag{ApprovalRequiredFlag}
    {
    }

    /// \brief Getter for the actual flag of approval
    ///
    /// \return the actual flag of approval
    bool GetApprovalRequiredFlag() const
    {
        return m_approvalRequiredFlag;
    }

private:
    bool m_approvalRequiredFlag;  /// variable that holds information about the actual flag of approval
};

/// Vda:: CampaignStateReq MessageVpm
class VdaCampaignStateReq : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaCampaignStateReq(ARATypes::CampaignStateType campaign_state)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaCampaignState)}
        , m_campaignState{campaign_state}
    {
    }

    /// \brief Getter for the actual state of the Campaign
    ///
    /// \return the actual state of the campaign
    ARATypes::CampaignStateType GetCampaignState() const
    {
        return m_campaignState;
    }

private:
    ARATypes::CampaignStateType m_campaignState;  /// variable that holds information about the actual state of the campaign
};

/// Vda:: SafetyConditions MessageVda
class VdaSafetyConditionsReq : public MessageVda
{
public:
    /// Parameterized constructor.
    explicit VdaSafetyConditionsReq(ARATypes::SafetyConditionsVectorType&& safety_conditions)
        : MessageVda{MessageInfo(MsgType::kPrcReq, MsgId::kVdaSafetyConditions)}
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

#endif  //MESSAGEVDA_HPP
