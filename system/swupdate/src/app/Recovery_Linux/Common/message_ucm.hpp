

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

/// @file         src/app/Ucm/Common/messageucm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEUCM_HPP
#define MESSAGEUCM_HPP

#include <vector>

#include "message.hpp"
#include "messageinfo.hpp"
#include "pkginfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageUcm : public Message
{
public:
    MessageUcm(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageUcm(const MessageUcm& that)
        : Message(that)
    {
    }
    /// Move Semantics
    MessageUcm(MessageUcm&& that) noexcept = delete;
    /// Copy Semantics
    MessageUcm& operator=(const MessageUcm& that)
    {
        if (this == &that) return *this;
        *this = that;
        return *this;
    }
    /// Move Semantics
    MessageUcm& operator=(MessageUcm&&) = delete;
};

class UcmTransferStartReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferStartReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferStart))
    {
    }
};

class UcmTransferStartRes : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferStartRes(bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferStart))
        , m_result(result)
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
    UcmTransferDataReq(const std::vector<uint8_t>& data)
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferData))
        , m_data(data)
    {
    }

    const std::vector<uint8_t>& getData() const
    {
        return m_data;
    }

private:
    std::vector<uint8_t> m_data;
};

class UcmTransferDataRes : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferDataRes(bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferData))
        , m_result(result)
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
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmTransferExit))
    {
    }
};

class UcmTransferExitRes : public MessageUcm
{
public:
    /// Default constructor.
    UcmTransferExitRes()
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmTransferExit))
    {
    }
};

class UcmProcessSwPackageReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmProcessSwPackageReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmProcessSwPackage))
    {
    }

private:
};

class UcmProcessSwPackageRes : public MessageUcm
{
public:
    /// Default constructor.
    UcmProcessSwPackageRes(Bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmProcessSwPackage))
        , m_result(result)
    {
    }

    Bool getResult()
    {
        return m_result;
    }

private:
    Bool m_result;
};

class UcmUpgradeResultNotify : public MessageUcm
{
public:
    explicit UcmUpgradeResultNotify(swupdate::com::UpgradeResultType result, swupdate::com::ErrorCode errorCode, UInt8 progress)
        : MessageUcm(MessageInfo(MsgType::kEvtInd, MsgId::kPmCurrentStatus))
        , m_result(result)
        , m_errorCode(errorCode)
        , m_progress(progress)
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

class UcmGetSwProcessProgressNotify : public MessageUcm
{
public:
    /// Default constructor.
    UcmGetSwProcessProgressNotify(UInt8 progress)
        : MessageUcm(MessageInfo(MsgType::kEvtInd, MsgId::kPmIndSwProcessProgress))
        , m_progress(progress)
    {
    }

    UInt8 getProgress() const
    {
        return m_progress;
    }

private:
    UInt8 m_progress;
};

class UcmGetUpgradeResultReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmGetUpgradeResultReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmGetUpgradeResult))
    {
    }
};

class UcmGetUpgradeResultRes : public MessageUcm
{
public:
    UcmGetUpgradeResultRes(swupdate::com::UpgradeResultType result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetUpgradeResult))
        , m_result(result)
    {
    }

    swupdate::com::UpgradeResultType getResult() const
    {
        return m_result;
    }

private:
    swupdate::com::UpgradeResultType m_result;
};

class UcmActivateReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmActivateReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate))
    {
    }
};

class UcmActivateRes : public MessageUcm
{
public:
    UcmActivateRes(Bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmActivate))
        , m_result(result)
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
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmFinish))
    {
    }
};

class UcmFinishRes : public MessageUcm
{
public:
    UcmFinishRes(Bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmFinish))
        , m_result(result)
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmRevertProcessedSwPackagesReq : public MessageUcm
{
public:
    /// Default constructor.
    UcmRevertProcessedSwPackagesReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmRevertProcessedSwPackages))
    {
    }
};

class UcmRevertProcessedSwPackagesRes : public MessageUcm
{
public:
    UcmRevertProcessedSwPackagesRes(Bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmRevertProcessedSwPackages))
        , m_result(result)
    {
    }

    bool getResult() const
    {
        return m_result;
    }

private:
    bool m_result;
};

class UcmRollbackReq : public MessageUcm
{
public:
    UcmRollbackReq()
        : MessageUcm(MessageInfo(MsgType::kPrcReq, MsgId::kPmRollback))
    {
    }
};

class UcmRollbackRes : public MessageUcm
{
public:
    UcmRollbackRes(Bool result)
        : MessageUcm(MessageInfo(MsgType::kPrcRes, MsgId::kPmRollback))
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

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGEUCM_HPP
