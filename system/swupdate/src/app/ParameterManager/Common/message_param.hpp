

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

/// @file         src/app/Ucm/Common/message_stm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MESSAGE_PARAM_HPP
#define MESSAGE_PARAM_HPP

#include <vector>

#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageParam : public Message
{
public:
    explicit MessageParam(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageParam(const MessageParam&) = default;
    /// Move Semantics
    MessageParam(MessageParam&& that) noexcept = delete;
    /// Copy Semantics
    MessageParam& operator=(const MessageParam& that) = default;
    /// Move Semantics
    MessageParam& operator=(MessageParam&&) = delete;
    ~MessageParam() override {} /*PRQA S 2635, 0204 EOF*/
};

class ParamInstallReq : public MessageParam
{
public:
    ParamInstallReq(const String& zipPath, const String& manifestPath)
        : MessageParam(MessageInfo(MsgType::kPrcReq, MsgId::kParameterInstall))
        , m_zipPath{zipPath}
        , m_manifestPath{manifestPath}
    {
    }

    String getZipPath() const
    {
        return m_zipPath;
    }
    String getManifestPath() const
    {
        return m_manifestPath;
    }

private:
    String m_zipPath{};
    String m_manifestPath{};
};

class ParamInstallRes : public MessageParam
{
public:
    explicit ParamInstallRes(Bool result)
        : MessageParam(MessageInfo(MsgType::kPrcRes, MsgId::kParameterInstall))
        , m_result{result}

    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result{};
};

class ParamFinishReq : public MessageParam
{
public:
    ParamFinishReq()
        : MessageParam(MessageInfo(MsgType::kPrcReq, MsgId::kParameterFinish))

    {
    }
};

class ParamFinishRes : public MessageParam
{
public:
    explicit ParamFinishRes(Bool result)
        : MessageParam(MessageInfo(MsgType::kPrcRes, MsgId::kParameterFinish))
        , m_result{result}

    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result{};
};

class ParamRollbackReq : public MessageParam
{
public:
    ParamRollbackReq()
        : MessageParam(MessageInfo(MsgType::kPrcReq, MsgId::kParameterRollback))
    {
    }
};

class ParamRollbackRes : public MessageParam
{
public:
    explicit ParamRollbackRes(Bool result)
        : MessageParam(MessageInfo(MsgType::kPrcRes, MsgId::kParameterRollback))
        , m_result{result}

    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result{};
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_PARAM_HPP
