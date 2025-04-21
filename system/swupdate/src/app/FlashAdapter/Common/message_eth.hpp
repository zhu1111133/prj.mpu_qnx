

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

/// @file         src/app/FlashAdapter/Common/message_eth.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_ETH_HPP
#define MESSAGE_ETH_HPP
#include "message.hpp"
#include "messageinfo.hpp"
#include "common_type.hpp"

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

class MessageEth : public Message
{
public:
    explicit MessageEth(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
    /// Copy Semantics
    MessageEth(const MessageEth&) = default;
    /// Move Semantics
    MessageEth(MessageEth&& that) noexcept = delete;
    /// Copy Semantics
    MessageEth& operator=(const MessageEth& that) = default;
    /// Move Semantics
    MessageEth& operator=(MessageEth&&) = delete;
    ~MessageEth() override = default; /*PRQA S 0204 EOF*/
};

class EthFWStartUpdateReq : public MessageEth
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    explicit EthFWStartUpdateReq(String packagePath)
        : MessageEth{MessageInfo(MsgType::kPrcReq, MsgId::kEthFWStartUpdate)}
        , m_packagePath(std::move(packagePath))
    {
    }

    String getPackagePath() const
    {
        return m_packagePath;
    }

private:
    String m_packagePath{""};
};

class EthFWStartUpdateRes : public MessageEth
{
public:
    explicit EthFWStartUpdateRes(Bool result)
        : MessageEth{MessageInfo(MsgType::kPrcRes, MsgId::kEthFWStartUpdate)}
        , m_result{result}
    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result{false};
};

class EthFWResultReadReq : public MessageEth
{
public:
    explicit EthFWResultReadReq()
        : MessageEth{MessageInfo(MsgType::kPrcReq, MsgId::kEthFWResultRead)}
    {
    }
};

class EthFWResultReadRes : public MessageEth
{
public:
    using UpdateCode = enum class UpdateCodeDef : UInt8 {
        NORMAL = 0U,
        IN_PROGRESS,
        COMPLETE_WAIT_FOR_REBOOT,
        FW_FILE_NOT_FOUND,
        FW_FILE_OPERATION_ERROR,
        FW_FILE_READ_ERROR,
        FW_FILE_SIZE_ERROR,
        GENERIC_ERROR
    };

    explicit EthFWResultReadRes(UpdateCode code, UInt8 process)
        : MessageEth{MessageInfo(MsgType::kPrcRes, MsgId::kEthFWResultRead)}
        , m_code{code}
        , m_progress{process}
    {
    }

    UpdateCode getCode() const
    {
        return m_code;
    }

    UInt8 getProgress() const
    {
        return m_progress;
    }

private:
    UpdateCode m_code{UpdateCode::NORMAL};
    UInt8 m_progress{0};
};

class EthFuseStatusReadReq : public MessageEth
{
public:
    EthFuseStatusReadReq()
        : MessageEth{MessageInfo(MsgType::kPrcReq, MsgId::kFuncEthEfuseStsReadReq)}
    {
    }
};

class EthFuseStatusReadRes : public MessageEth
{
public:
    explicit EthFuseStatusReadRes(EfuseStatus sts, Bool result)
        : MessageEth{MessageInfo(MsgType::kPrcRes, MsgId::kFuncEthEfuseStsReadRes)}
        , m_efuseStatus{sts}
        , m_getResult{result}
    {
    }

    EfuseStatus getEfuseStatus() const
    {
        return m_efuseStatus;
    }

    Bool getEfuseResult() const
    {
        return m_getResult;
    }

private:
    EfuseStatus m_efuseStatus{EfuseStatus::NONE_EFUSE};
    Bool m_getResult{false};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_ETH_HPP
