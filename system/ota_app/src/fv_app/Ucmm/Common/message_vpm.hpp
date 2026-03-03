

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

/// @file         src/app/Ucmm/Common/messagevpm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEVPM_HPP
#define MESSAGEVPM_HPP
#include "message.hpp"
#include "messageinfo.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2524, 2659, 2966, 4024 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4024 # (optional) re-enable last rule; remove or adjust as needed */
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
/// Vpm:: base class

class MessageVpm : public Message
{
public:
    /// Parameterized constructor.
    explicit MessageVpm(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

/// Vpm VpmAllowCampaignReq req MessageVpm
class VpmAllowCampaignReq : public MessageVpm
{
public:
    /// Default constructor.
    VpmAllowCampaignReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmAllowCampaign)}
    {
    }
};

/// Vpm VpmAllowCampaignRes res MessageVpm
class VpmAllowCampaignRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmAllowCampaignRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmAllowCampaign)}
    {
    }
};

/// Vpm VpmCancelCampaignReq req MessageVpm
class VpmCancelCampaignReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmCancelCampaignReq(bool DisableCampaign)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmCancelCampaign)}
        , m_disableCampaign{DisableCampaign}
    {
    }

    /// \brief Getter for the status of DisableCampaign
    ///
    /// \return the status of DisableCampaign
    bool GetDisableCampaigns() const
    {
        return m_disableCampaign;
    }

private:
    bool m_disableCampaign;
};

/// Vpm VpmCancelCampaignRes res MessageVpm
class VpmCancelCampaignRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmCancelCampaignRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmCancelCampaign)}
    {
    }
};

/// Vpm SwPackageInventoryReq req MessageVpm
class VpmSwPackageInventoryReq : public MessageVpm /*PRQA S 0204 EOF*/
{
public:
    /// Parameterized constructor.
    explicit VpmSwPackageInventoryReq(ARATypes::SwNameVersionVectorType&& availableSwps)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmSwPackageInventory)}
        , m_availableSwps(std::move(availableSwps))
    {
    }

    /// \brief Getter for the available software packages
    ///
    /// \return the available software packages
    ARATypes::SwNameVersionVectorType GetAvailableSwps() const
    {
        return m_availableSwps;
    }

private:
    ARATypes::SwNameVersionVectorType m_availableSwps;  /// variable that holds the available software packages
};
///  Vpm SwPackageInventoryReq res MessageVpm
class VpmSwPackageInventoryRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmSwPackageInventoryRes(ARATypes::SwNameVersionVectorType&& requiredSwps)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmSwPackageInventory)}
        , m_requiredSwps(std::move(requiredSwps))
    {
    }

    /// \brief Getter for the required software packages
    ///
    /// \return the required software packages
    ARATypes::SwNameVersionVectorType GetRequiredSwps() const
    {
        return m_requiredSwps;
    }

private:
    ARATypes::SwNameVersionVectorType m_requiredSwps;  /// variable that hods the required software packages
};

/// Vpm:: SafetyConditions MessageVsm
class VpmSafetyConditionsReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmSafetyConditionsReq(ARATypes::SafetyConditionsVectorType&& safetyConditions)
        : MessageVpm{MessageInfo(MsgType::kEvtReq, MsgId::kVpmSafetyConditions)}
        , m_safetyConditions(std::move(safetyConditions))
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

///  Vpm GetSwClusterInfo req MessageVpm
class VpmGetSwClusterInfoReq : public MessageVpm
{
public:
    /// Default constructor.
    VpmGetSwClusterInfoReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmGetSwClusterInfo)}
    {
    }
};

///  Vpm GetSwClusterInfo res MessageVpm
class VpmGetSwClusterInfoRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetSwClusterInfoRes(ARATypes::SwClusterInfoVectorType& SwInfo)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmGetSwClusterInfo)}
        , m_SwInfo(std::move(SwInfo))
    {
    }

    /// \brief Getter for the information about the software clusters
    ///
    /// \return the information about the software clusters
    ARATypes::SwClusterInfoVectorType getSwInfo() const
    {
        return m_SwInfo;
    }

private:
    ARATypes::SwClusterInfoVectorType m_SwInfo;  /// variable that holds information about the software clusters
};

///  Vpm GetSwPackages req MessageVpm
class VpmGetSwPackagesReq : public MessageVpm
{
public:
    /// Default constructor.
    VpmGetSwPackagesReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmGetSwPackages)}
    {
    }
};

///  Vpm GetSwPackages res MessageVpm
class VpmGetSwPackagesRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetSwPackagesRes(ARATypes::SwPackageInfoVectorType& Packages)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmGetSwPackages)}
        , m_Packages(std::move(Packages))
    {
    }

    /// \brief Getter for the software packages
    ///
    /// \return the software packages
    ARATypes::SwPackageInfoVectorType getSwInfo() const
    {
        return m_Packages;
    }

private:
    ARATypes::SwPackageInfoVectorType m_Packages;  /// variable that holds the software packages
};

///  Vpm TransferStart req MessageVpm
class VpmTransferStartReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferStartReq(SwNameType&& software_package_name)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmTransferStart)}
        , m_SoftwarePackageName(std::move(software_package_name))
    {
    }

    /// \brief Getter for the name of the vehicle/ software package to be transferred
    ///
    /// \return the name of the vehicle/ software package to be transferred
    SwNameType getSoftwarePackageName() const
    {
        return m_SoftwarePackageName;
    }

private:
    SwNameType m_SoftwarePackageName;  /// variable that holds the name of the vehicle/ software package to be transferred
};

///  Vpm TransferStart res MessageVpm
class VpmTransferStartRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferStartRes(ARATypes::TransferIdType&& id)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart)}
        , m_id{std::move(id)}
    {
    }

    /// \brief Getter for the tranfer ID of the vehicle/ software package to be transferred
    ///
    /// \return /// the transfer id of the vehicle/ software package to be transferred
    ARATypes::TransferIdType getTransferId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the vehicle/ software package to be transferred
};

///  Vpm TransferVehiclePackage req MessageVpm
class VpmTransferVehiclePackageReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferVehiclePackageReq(std::uint64_t size)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmTransferVehiclePackage)}
        , m_size{size}
    {
    }

    /// \brief Getter for the size of the Vehicle package
    ///
    /// \return the size of the vehicle package
    std::uint64_t getSize() const
    {
        return m_size;
    }

private:
    std::uint64_t m_size;  /// variable that holds the size of the vehicle package
};

///  Vpm TransferVehiclePackage res MessageVpm
class VpmTransferVehiclePackageRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferVehiclePackageRes(ARATypes::TransferIdType&& id)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage)}
        , m_id{std::move(id)}
    {
    }

    /// \brief Getter for the tranfer ID of the Vehicle package
    ///
    /// \return the transfer id of the vehicle package
    ARATypes::TransferIdType getTransferId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that golds the transfer id of the vehicle package
};

///  Vpm TransferData req MessageVpm
class VpmTransferDataReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferDataReq(ARATypes::TransferIdType&& id, ARATypes::ByteVectorType&& data, std::uint64_t blockCounter)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmTransferData)}
        , m_id{std::move(id)}
        , m_data(std::move(data))
        , m_blockCounter{blockCounter}
    {
    }

    /// \brief Getter for the transfer ID of the tranferring package
    ///
    /// \return the transfer id of the package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

    /// \brief Getter for the current data of the transferring package
    ///
    /// \return the current data to be transmitted
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    ARATypes::ByteVectorType& getData() &
    {
        return m_data;
    }

    /// \brief Getter for the current block counter of the transferring package
    ///
    /// \return the current block counter
    std::uint64_t getBlockCounter() const
    {
        return m_blockCounter;
    }

private:
    ARATypes::TransferIdType m_id;    /// variable that holds the transfer id of the package
    ARATypes::ByteVectorType m_data;  /// variable that holds the current data of the transferring package
    std::uint64_t m_blockCounter;     /// variable that holds the current block counter of the transferring package
};

///  Vpm TransferData res MessageVpm
class VpmTransferDataRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmTransferDataRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData)}
    {
    }
};

///  Vpm TransferExit req MessageVpm
class VpmTransferExitReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferExitReq(ARATypes::TransferIdType&& id)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmTransferExit)}
        , m_id{std::move(id)}
    {
    }

    /// \brief Getter for the transfer ID of the transferred package
    ///
    /// \return the transfer id of the package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the transferred package
};

///  Vpm TransferExit res MessageVpm
class VpmTransferExitRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmTransferExitRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit)}
    {
    }
};

///  Vpm DeleteTransfer req MessageVpm
class VpmDeleteTransferReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmDeleteTransferReq(ARATypes::TransferIdType&& id)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmDeleteTransfer)}
        , m_id{std::move(id)}
    {
    }

    /// \brief Getter for the transfer ID of the package
    ///
    /// \return the transfer id of the package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the package
};

///  Vpm DeleteTransfer res MessageVpm
class VpmDeleteTransferRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmDeleteTransferRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmDeleteTransfer)}
    {
    }
};

///  Vpm Cancel req MessageVpm
class VpmCancelReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmCancelReq(ARATypes::TransferIdType&& id)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmCancel)}
        , m_id{std::move(id)}
    {
    }

    /// \brief Getter for the transfer ID of the package to be canceled
    ///
    /// \return the transfer id of the package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that hold the transfer id of the package
};

///  Vpm Cancel res MessageVpm
class VpmCancelRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmCancelRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmCancel)}
    {
    }
};

///  Vpm GetHistory req MessageVpm
class VpmGetCampaignHistoryReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetCampaignHistoryReq(std::uint64_t timestampGE, std::uint64_t timestampLT)
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmGetCampaignHistory)}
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

///  Vpm GetHistory res MessageVpm
class VpmGetCampaignHistoryRes : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetCampaignHistoryRes(ARATypes::CampaignHistoryType&& history)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmGetCampaignHistory)}
        /* PRQA S 2966 EOF #RB_DEVIATION_PJ-W3_dataflow_2966 */
        , m_history{std::move(history)}
    {
    }

    /// \brief Getter for the history of the package
    ///
    /// \return the history of the package
    ARATypes::CampaignHistoryType GetCampaignHistory() const
    {
        return m_history;
    }

private:
    ARATypes::CampaignHistoryType m_history;  /// variable that holds information about the history of the package
};

/// Vpm:: TransferStateReq MessageVpm
class VpmTransferStateReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmTransferStateReq(ARATypes::TransferStateType transfer_state)
        : MessageVpm{MessageInfo(MsgType::kEvtReq, MsgId::kVpmTransferState)}
        , m_transfer_state{transfer_state}
    {
    }

    /// \brief Getter for the actual state of the transfer
    ///
    /// \return the actual state of the transfer
    ARATypes::TransferStateType GetTransferState() const
    {
        return m_transfer_state;
    }

private:
    ARATypes::TransferStateType m_transfer_state;  /// variable that holds information about the actual state of the transfer
};

/// Vpm:: RequestedPackageReq MessageVpm
class VpmRequestedPackageReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmRequestedPackageReq(ARATypes::SwNameVersionType&& requested_package)
        : MessageVpm{MessageInfo(MsgType::kEvtReq, MsgId::kVpmRequestedPackage)}
        , m_requested_package{std::move(requested_package)}
    {
    }

    /// \brief Getter for the actual requested package
    ///
    /// \return the actual requested package
    ARATypes::SwNameVersionType GetRequestedPackage() const
    {
        return m_requested_package;
    }

private:
    ARATypes::SwNameVersionType m_requested_package;  /// variable that holds requested package
};

///  Vpm GetUpgradeResult req MessageVpm
class VpmGetUpgradeResultReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetUpgradeResultReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmGetUpgradeResult)}
    {
    }
};

///  Vpm GetUpgradeResult res MessageVpm
class VpmGetUpgradeResultRes : public MessageVpm
{
public:
    explicit VpmGetUpgradeResultRes(ARATypes::UpgradeResultVectorType&& result)
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmGetUpgradeResult)}
        , m_upgradeResult{std::move(result)}
    {
    }

    ARATypes::UpgradeResultVectorType getResults() const { return m_upgradeResult; }

private:
    ARATypes::UpgradeResultVectorType m_upgradeResult;
};

///  Vpm Activate req MessageVpm
class VpmActivateReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    VpmActivateReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmActivate)}
    {
    }
};

///  Vpm Activate res MessageVpm
class VpmActivateRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmActivateRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmActivate)}
    {
    }
};

///  Vpm Finish req MessageVpm
class VpmFinishReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    VpmFinishReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmFinish)}
    {
    }
};

///  Vpm Finish res MessageVpm
class VpmFinishRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmFinishRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmFinish)}
    {
    }
};

///  Vpm Revert req MessageVpm
class VpmRevertReq : public MessageVpm
{
public:
    VpmRevertReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmRevert)}
    {
    }
};

///  Vpm Revert res MessageVpm
class VpmRevertRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmRevertRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmRevert)}
    {
    }
};

///  Vpm Revert req MessageVpm
class VpmRollbackReq : public MessageVpm
{
public:
    VpmRollbackReq()
        : MessageVpm{MessageInfo(MsgType::kPrcReq, MsgId::kVpmRollback)}
    {
    }
};

///  Vpm Rollback res MessageVpm
class VpmRollbackRes : public MessageVpm
{
public:
    /// Default constructor.
    VpmRollbackRes()
        : MessageVpm{MessageInfo(MsgType::kPrcRes, MsgId::kVpmRollback)}
    {
    }
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEVPM_HPP
