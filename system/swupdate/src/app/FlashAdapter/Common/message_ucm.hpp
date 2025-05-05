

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

/// @file         src/app/FlashAdapter/Common/message_ucm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SRC_FLASH_ADAPTER_COMMON_MESSAGE_FLAUCM_HPP__
#define SRC_FLASH_ADAPTER_COMMON_MESSAGE_FLAUCM_HPP__

#include <vector>

#include "message.hpp"
#include "typesdefine.hpp"
#include "messageinfo.hpp"
#include "eventinfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageUcm : public Message
{
public:
    explicit MessageUcm(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }

    /// Copy Semantics
    MessageUcm(const MessageUcm&) = default;
    /// Move Semantics
    MessageUcm(MessageUcm&& that) noexcept = delete;
    /// Copy Semantics
    MessageUcm& operator=(const MessageUcm& that) = default;
    /// Move Semantics
    MessageUcm& operator=(MessageUcm&&) = delete;
    ~MessageUcm() override = default; /*PRQA S 0204 EOF*/
};

class UcmTransferStartReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferStartReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferStart)}
    {
    }
};

class UcmTransferStartRes : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmTransferStartRes(bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferStart)}
        , m_result{result}
    {
    }
    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmTransferDataReq : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmTransferDataReq(const std::vector<uint8_t>& data, UInt64 blockCounter)
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferData)}
        , m_data{data}
        , m_blockCounter{blockCounter}
    {
    }

    // For fixing qacpp-6.2.0:4619
    void getData() && = delete;
    const std::vector<uint8_t>& getData() const&
    {
        return m_data;
    }

    UInt64 getBlockCounter() const
    {
        return m_blockCounter;
    }

private:
    std::vector<uint8_t> m_data;
    UInt64 m_blockCounter;
};

class UcmTransferDataRes : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmTransferDataRes(Bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferData)}
        , m_result{result}
    {
    }
    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmTransferExitReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferExitReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferExit)}
    {
    }
};

class UcmTransferExitRes : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferExitRes()
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferExit)}
    {
    }
};

class UcmProcessSwPackageReq : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmProcessSwPackageReq(const String& packagePath)
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmProcessSwPackage)}
        , m_packagePath{packagePath}
    {
    }

    // for fixing qacpp-6.2.0:4619
    void packagePath() && = delete;
    const String& packagePath() const&
    {
        return m_packagePath;
    }

private:
    String m_packagePath{};
};

class UcmProcessSwPackageRes : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmProcessSwPackageRes(Bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmProcessSwPackage)}
        , m_result{result}
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmGetUpgradeResultReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmGetUpgradeResultReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmGetUpgradeResult)}
    {
    }
};

class UcmGetUpgradeResultRes : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmGetUpgradeResultRes(swupdate::com::UpgradeResultType result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmGetUpgradeResult)}
        , m_result{result}
    {
    }

    swupdate::com::UpgradeResultType getResult() const
    {
        return m_result;
    }

private:
    swupdate::com::UpgradeResultType m_result;
};

class UcmUpgradeResultNotify : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmUpgradeResultNotify(swupdate::com::UpgradeResultType result, swupdate::com::ErrorCode errorCode, UInt8 progress)
        : MessageUcm{MessageInfo(MsgType::kEvtInd, MsgId::kPmCurrentStatus)}
        , m_result{result}
        , m_errorCode{errorCode}
        , m_progress{progress}
    {
    }

    swupdate::com::UpgradeResultType getResult() const
    {
        return m_result;
    }

    swupdate::com::ErrorCode getCode() const
    {
        return m_errorCode;
    }

    UInt8 getProgress() const
    {
        return m_progress;
    }

private:
    swupdate::com::UpgradeResultType m_result;
    swupdate::com::ErrorCode m_errorCode;
    UInt8 m_progress;
};

class UcmActivateReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmActivateReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate)}
    {
    }
};

class UcmActivateRes : public MessageUcm
{
public:
    /// Default constructor.
    explicit UcmActivateRes(bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmActivate)}
        , m_result{result}
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmFinishReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmFinishReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmFinish)}
    {
    }
};

class UcmFinishRes : public MessageUcm
{
public:
    explicit UcmFinishRes(Bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmFinish)}
        , m_result{result}
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

/// Ucm RevertProcessedSwPackages req message
class UcmRevertProcessedSwPackagesReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    UcmRevertProcessedSwPackagesReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmRevertProcessedSwPackages)}
    {
    }
};

/// Ucm RevertProcessedSwPackages res message
class UcmRevertProcessedSwPackagesRes : public MessageUcm
{
public:
    explicit UcmRevertProcessedSwPackagesRes(Bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmRevertProcessedSwPackages)}
        , m_result{result}
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

/// Ucm Rollback req message
class UcmRollbackReq : public MessageUcm
{
public:
    /// Parameterized constructor.
    UcmRollbackReq()
        : MessageUcm{MessageInfo(MsgType::kPrcReq, MsgId::kPmRollback)}
    {
    }
};

/// Ucm Rollback res message
class UcmRollbackRes : public MessageUcm
{
public:
    explicit UcmRollbackRes(Bool result)
        : MessageUcm{MessageInfo(MsgType::kPrcRes, MsgId::kPmRollback)}
        , m_result{result}
    {
    }
    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
#endif  //SRC_FLASH_ADAPTER_COMMON_MESSAGE_FLAUCM_HPP__
