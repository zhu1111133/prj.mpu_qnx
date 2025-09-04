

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

/// @file         src/app/Ucmm/Common/messageucm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEUCM_HPP
#define MESSAGEUCM_HPP

#include "message.hpp"
#include "typesdefine.hpp"
#include "messageinfo.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using UcmId = String;                               /// using ara::core::String
using LogLevelTypeOutput = ARATypes::LogLevelType;  /// using ARATypes::LogLevelType

/// Ucm:: base message
class MessageUcm : public Message
{
public:
    /// Parameterized constructor.
    explicit MessageUcm(const MessageInfo& msgInfo, const UcmId& ucmId)
        : Message(msgInfo)
        , m_ucmId(ucmId)
    {
    }

    MessageUcm(const MessageUcm&) = delete;
    MessageUcm(MessageUcm&&) = delete;
    MessageUcm& operator=(const MessageUcm&) = delete;
    MessageUcm& operator=(MessageUcm&&) = delete;
    /// Default destructor
    ~MessageUcm() override = default; /*PRQA S 0204 EOF*/

    /// \brief Getter for the ID of the UCM Sub
    ///
    /// \return the ID of the UCM Sub
    UcmId getUcmId() const
    {
        return m_ucmId;
    }

private:
    UcmId m_ucmId;  /// Empty means that Send to all and merge the results
};

/// Ucm GetSwClusterInfo req message
class UcmGetSwClusterInfoReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwClusterInfoReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetSwClusterInfo), ucmId)
    {
    }
};

/// Ucm GetSwClusterInfo res message
class UcmGetSwClusterInfoRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwClusterInfoRes(const UcmId& ucmId, ARATypes::SwClusterInfoVectorType&& swInfo)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwClusterInfo), ucmId)
        , m_SwInfo(std::move(swInfo))
    {
    }

    /// \brief Getter for the information about the present Software clusters
    ///
    /// \return information about the present software clusters
    ARATypes::SwClusterInfoVectorType getSwInfo() const
    {
        return m_SwInfo;
    }

private:
    ARATypes::SwClusterInfoVectorType m_SwInfo;  /// variable that holds information about the software clusters
};

/// Ucm GetSwClusterChangeInfo req message
class UcmGetSwClusterChangeInfoReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwClusterChangeInfoReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetSwClusterChangeInfo), ucmId)
    {
    }
};
/// Ucm GetSwClusterChangeInfo res message
class UcmGetSwClusterChangeInfoRes : public MessageUcm
{
public:
    explicit UcmGetSwClusterChangeInfoRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwClusterChangeInfo), ucmId)
    {
    }
    /// Parameterized constructor.
    UcmGetSwClusterChangeInfoRes(const UcmId& ucmId, ARATypes::SwClusterInfoVectorType&& SwInfo)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwClusterChangeInfo), ucmId)
        , m_SwInfo(std::move(SwInfo))
    {
    }

    /// \brief Getter for the information about the changed Software clusters
    ///
    /// \return information about the modified software clusters
    ARATypes::SwClusterInfoVectorType getSwInfo() const
    {
        return m_SwInfo;
    }

private:
    ARATypes::SwClusterInfoVectorType m_SwInfo{};  /// variable that holds the information about the modified software clusters
};

/// Ucm GetSwPackages req message
class UcmGetSwPackagesReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwPackagesReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetSwPackages), ucmId)
    {
    }
};

/// Ucm GetSwPackages res message
class UcmGetSwPackagesRes : public MessageUcm
{
public:
    explicit UcmGetSwPackagesRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwPackages), ucmId)
    {
    }
    /// Parameterized constructor.
    UcmGetSwPackagesRes(const UcmId& ucmId, ARATypes::SwPackageInfoVectorType&& Packages)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwPackages), ucmId)
        , m_Packages(std::move(Packages))
    {
    }

    /// \brief Getter for the transferred Software packages
    ///
    /// \return information about the transferred software packages
    ARATypes::SwPackageInfoVectorType getSwInfo() const
    {
        return m_Packages;
    }

private:
    ARATypes::SwPackageInfoVectorType m_Packages{};  /// variable that holds information about the transferred software packages
};


/// Ucm TransferStart req message
class UcmTransferStartReqProxy : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferStartReqProxy(const UcmId& ucmId, std::uint64_t&& size)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferStartProxy), ucmId)
        , m_size(std::move(size))
    {
    }

    /// \brief Getter for the size of the software package to be transferred
    ///
    /// \return the size of the software package to be transferred
    std::uint64_t getSize() const
    {
        return m_size;
    }

private:
    std::uint64_t m_size;  /// the variable that holds the size of the software package to be transferred
};



/// Ucm TransferData req message
class UcmTransferDataProxy : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferDataProxy(const UcmId& ucmId, std::uint64_t&& size)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageDataProxy), ucmId)
        , m_size(std::move(size))
    {
    }

    /// \brief Getter for the size of the software package to be transferred
    ///
    /// \return the size of the software package to be transferred
    std::uint64_t getSize() const
    {
        return m_size;
    }

private:
    std::uint64_t m_size;  /// the variable that holds the size of the software package to be transferred
};


class UcmTransferExitReqProxy : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmTransferExitReqProxy(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferExitProxy), ucmId)
    {
    }
};


class UcmProcessSwPackageReqProxy : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmProcessSwPackageReqProxy(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmProcessSwPackageProxy), ucmId)
    {
    }
};


class UcmActiveProxy : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmActiveProxy(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmAcitveProxy), ucmId)
    {
    }
};


/// Ucm TransferStart req message
class UcmTransferStartReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferStartReq(const UcmId& ucmId, std::uint64_t&& size)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferStart), ucmId)
        , m_size(std::move(size))
    {
    }

    /// \brief Getter for the size of the software package to be transferred
    ///
    /// \return the size of the software package to be transferred
    std::uint64_t getSize() const
    {
        return m_size;
    }

private:
    std::uint64_t m_size;  /// the variable that holds the size of the software package to be transferred
};

/// Ucm TransferStart res message
class UcmTransferStartRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferStartRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferStart), ucmId)
    {
    }
    /// Parameterized constructor.
    UcmTransferStartRes(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferStart), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer ID of the Software package
    ///
    /// \return the transfer id of the software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id{};  /// variable that holds the transfer id of the software package
};

/// Ucm TransferData req message
class UcmTransferDataReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    /* RULECHECKER_comment(1,1, check_max_parameters, "initial architectural decision", true_no_defect); */
    explicit UcmTransferDataReq(const UcmId& ucmId, ARATypes::TransferIdType&& id, ARATypes::ByteVectorType&& data, std::uint64_t&& blockCounter)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferData), ucmId)
        , m_id(std::move(id))
        , m_data(std::move(data))
        , m_blockCounter(std::move(blockCounter))
    {
    }

    /// \brief Getter for the transfer ID of the tranferring software package
    ///
    /// \return the transfer id of the software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

    /// \brief Getter for the current data of the transferring software package
    ///
    /// \return the current data to be transmitted
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    ARATypes::ByteVectorType& getData()
    {
        return m_data;
    }

    /// \brief Getter for the current block counter of the transferring software package
    ///
    /// \return the current block counter
    std::uint64_t getBlockCounter() const
    {
        return m_blockCounter;
    }

private:
    ARATypes::TransferIdType m_id;    /// variable that holds the transfer id of the software package
    ARATypes::ByteVectorType m_data;  /// variable that holds the current data of the transferring software package
    std::uint64_t m_blockCounter;     /// variable that holds the current block counter of the transferring software package
};

/// Ucm TransferData res message
class UcmTransferDataRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferDataRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferData), ucmId)
    {
    }
};

/// Ucm TransferExit req message
class UcmTransferExitReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferExitReq(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferExit), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer ID of the transferred software package
    ///
    /// \return the transfer id of the software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the transferred software package
};

/// Ucm TransferExit res message
class UcmTransferExitRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmTransferExitRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferExit), ucmId)
    {
    }
};

/// Ucm DeleteTransfer req message
class UcmDeleteTransferReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmDeleteTransferReq(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmDeleteTransfer), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer ID of the software package
    ///
    /// \return the transfer id of the software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the software package
};

/// Ucm DeleteTransfer res message
class UcmDeleteTransferRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmDeleteTransferRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmDeleteTransfer), ucmId)
    {
    }
};

/// Ucm ProcessSwPackage req message
class UcmProcessSwPackageReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmProcessSwPackageReq(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmProcessSwPackage), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer id of the processed software package
    ///
    /// \return the transfer id of the processed software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the processed software package
};

/// Ucm ProcessSwPackage res message
class UcmProcessSwPackageRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmProcessSwPackageRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmProcessSwPackage), ucmId)
    {
    }
};

/// Ucm RevertProcessedSwPackages req message
class UcmRevertProcessedSwPackagesReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmRevertProcessedSwPackagesReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmRevertProcessedSwPackages), ucmId)
    {
    }
};

/// Ucm RevertProcessedSwPackages res message
class UcmRevertProcessedSwPackagesRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmRevertProcessedSwPackagesRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmRevertProcessedSwPackages), ucmId)
    {
    }
};

/// Ucm GetSwProcessProgress req message
class UcmGetSwProcessProgressReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwProcessProgressReq(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetSwProcessProgress), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer id of the currently processing software package
    ///
    /// \return the transfer id of the currently processing software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that holds the transfer id of the currently processing software package
};

/// Ucm GetSwProcessProgress res message
class UcmGetSwProcessProgressRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetSwProcessProgressRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwProcessProgress), ucmId)
        , m_progress{0}
    {
    }
    /// Parameterized constructor.
    UcmGetSwProcessProgressRes(const UcmId& ucmId, std::uint8_t&& progress)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwProcessProgress), ucmId)
        , m_progress(std::move(progress))
    {
    }

    /// \brief Getter for the progress of the transfer of the software package
    ///
    /// \return the progress of the transfer of the software package
    std::uint8_t getProgress() const
    {
        return m_progress;
    }

private:
    std::uint8_t m_progress;  /// variable that holds the progress of the transfer of the software package
};

/// Ucm Cancel req message
class UcmCancelReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmCancelReq(const UcmId& ucmId, ARATypes::TransferIdType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmCancel), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the transfer ID of the software package to be canceled
    ///
    /// \return the transfer id of the software package
    ARATypes::TransferIdType getId() const
    {
        return m_id;
    }

private:
    ARATypes::TransferIdType m_id;  /// variable that hold the transfer id of the software package
};

/// Ucm Cancel res message
class UcmCancelRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmCancelRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmCancel), ucmId)
    {
    }
};

/// Ucm Rollback req message
class UcmRollbackReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmRollbackReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmRollback), ucmId)
    {
    }
};

/// Ucm Rollback res message
class UcmRollbackRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmRollbackRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmRollback), ucmId)
    {
    }
};

/// Ucm Activate req message
class UcmActivateReq : public MessageUcm
{
public:
    // UcmActivateReq(const UcmId& ucmId, SwNameVectorType&& preActivate, SwNameVectorType&& verify)
    /// Parameterized constructor.
    explicit UcmActivateReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate), ucmId)
    // , m_preActivate(std::move(preActivate))
    // , m_verify(std::move(verify))
    {
    }

    // SwNameVectorType& GetPreActivate()
    // {
    //     return m_preActivate;
    // }
    // SwNameVectorType& GetVerify()
    // {
    //     return m_verify;
    // }

private:
    // SwNameVectorType m_preActivate;
    // SwNameVectorType m_verify;
};
/// Ucm Activate res message
class UcmActivateRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmActivateRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmActivate), ucmId)
    {
    }
};

/// Ucm Finish req message
class UcmFinishReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmFinishReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmFinish), ucmId)
    {
    }
};

/// Ucm Finish res message
class UcmFinishRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmFinishRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmFinish), ucmId)
    {
    }
};

/// Ucm SetLogLevel req message
class UcmSetLogLevelReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmSetLogLevelReq(const UcmId& ucmId, LogLevelTypeOutput&& logLevel)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmSetLogLevel), ucmId)
        , m_logLevel(std::move(logLevel))
    {
    }

    /// \brief Getter for the level of the logging facility
    ///
    /// \return the level of the logging facility
    LogLevelTypeOutput getLogLevel() const
    {
        return m_logLevel;
    }

private:
    LogLevelTypeOutput m_logLevel;  /// variable that holds the level of the logging facility
};

/// Ucm SetLogLevel res message
class UcmSetLogLevelRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmSetLogLevelRes(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmSetLogLevel), ucmId)
    {
    }
};

/// Ucm GetLog req message
class UcmGetLogReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetLogReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetLog), ucmId)
    {
    }
};

/// Ucm GetLog res message
class UcmGetLogRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetLogRes(const UcmId& ucmId, ARATypes::ByteVectorType&& log)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetLog), ucmId)
        , m_log(std::move(log))
    {
    }

    /// \brief Getter for the log
    ///
    /// \return the logger
    ARATypes::ByteVectorType getLog() const
    {
        return m_log;
    }

private:
    ARATypes::ByteVectorType m_log;  /// variable that holds information about the log
};

/// Ucm GetHistory req message
class UcmGetHistoryReq : public Message
{
public:
    /// Parameterized constructor.
    explicit UcmGetHistoryReq(const Vector<UcmId>& ucmIds, UInt64 timestampGE, UInt64 timestampLT)
        : Message(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetHistory))
        , m_timestampGE(std::move(timestampGE))
        , m_timestampLT(std::move(timestampLT))
        , m_ucmIds{ucmIds}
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

    const Vector<UcmId>& getUcmIds() const { return m_ucmIds; }

private:
    std::uint64_t m_timestampGE;  /// variable that holds the GE timestamp
    std::uint64_t m_timestampLT;  /// variable that holds the LT timestamp
    Vector<UcmId> m_ucmIds;
};

/// Ucm GetHistory res message
class UcmGetHistoryRes : public Message
{
public:
    /// Parameterized constructor.
    explicit UcmGetHistoryRes(ARATypes::CampaignHistoryType&& history)
        : Message(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetHistory))
        , m_history(std::move(history))
    {
    }

    /// \brief Getter for the history of the software package
    ///
    /// \return the history of the software package
    ARATypes::CampaignHistoryType getHistory() const
    {
        return m_history;
    }

private:
    ARATypes::CampaignHistoryType m_history;  /// variable that holds information about the history of the software package
};

/// Ucm GetId req message
class UcmGetIdReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetIdReq(const UcmId& ucmId)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetId), ucmId)
    {
    }
};

/// Ucm GetId res message
class UcmGetIdRes : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmGetIdRes(const UcmId& ucmId, UCMIdentifierType&& id)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetId), ucmId)
        , m_id(std::move(id))
    {
    }

    /// \brief Getter for the id of the UCM Sub
    ///
    /// \return the id of the UCM Sub
    UCMIdentifierType getId() const
    {
        return m_id;
    }

private:
    UCMIdentifierType m_id;  /// variable that holds the id of the ucm sub
};

/// Ucm:: CurrentStatus message
class UcmCurrentStatusInd : public MessageUcm
{
public:
    /// Parameterized constructor.
    explicit UcmCurrentStatusInd(const UcmId& ucmId, ARATypes::PackageManagerStatusType&& CurrentStatus)
        : MessageUcm(MessageInfo(MsgType::kEvtInd, MsgId::kPmCurrentStatus), ucmId)
        , m_CurrentStatus(std::move(CurrentStatus))
    {
    }

    /// \brief Getter for the current status of the UCM Sub
    ///
    /// \return the current status of the UCM Sub
    ARATypes::PackageManagerStatusType getCurrentStatus() const
    {
        return m_CurrentStatus;
    }

private:
    ARATypes::PackageManagerStatusType m_CurrentStatus;  /// variable that holds the current status of the ucm sub
};

/// Ucm GetUpgradeResult req message
class UcmGetUpgradeResultReq : public Message
{
public:
    /// Parameterized constructor.
    explicit UcmGetUpgradeResultReq(const Vector<UcmId>& ucmIds)
        : Message(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetUpgradeResult))
        , m_ucmIds{ucmIds}
    {
    }

    const Vector<UcmId>& getUcmIds() const { return m_ucmIds; }

private:
    Vector<UcmId> m_ucmIds;
};

/// Ucm GetUpgradeResult res message
class UcmGetUpgradeResultRes : public Message
{
public:
    /// Parameterized constructor.
    explicit UcmGetUpgradeResultRes(ARATypes::UpgradeResultVectorType&& results)
        : Message(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetUpgradeResult))
        , m_upgradeResultVector(std::move(results))
    {
    }

    /// \brief Getter for the history of the software package
    ///
    /// \return the history of the software package
    ARATypes::UpgradeResultVectorType getResults() const
    {
        return m_upgradeResultVector;
    }

private:
    ARATypes::UpgradeResultVectorType m_upgradeResultVector;  /// variable that holds information about the history of the software package
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEUCM_HPP
