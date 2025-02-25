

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

/// @file         src/app/Ucm/Common/messagefun.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEFUN_HPP
#define MESSAGEFUN_HPP

#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::SeqId;

class MessageFunc : public Message
{
public:
    explicit MessageFunc(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    explicit MessageFunc(const MessageInfo& msgInfo, SeqId seqId)
        : Message(msgInfo, seqId, false)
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

class FuncParameterStartupCheck : public MessageFunc
{
public:
    explicit FuncParameterStartupCheck()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncStartupCheck))
    {
    }
};

class FuncParameterIntegrityCheck : public MessageFunc
{
public:
    explicit FuncParameterIntegrityCheck()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncIntegrityCheck))
    {
    }
};

class FuncParameterInstallPreCheck : public MessageFunc
{
public:
    explicit FuncParameterInstallPreCheck()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncInstallPreCheck))
    {
    }
};

class FuncParameterCheckParameterListFiles : public MessageFunc
{
public:
    explicit FuncParameterCheckParameterListFiles()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncListFileCheck))
    {
    }
};

class FuncParameterCheckFinish : public MessageFunc
{
public:
    explicit FuncParameterCheckFinish(Bool result, Bool notifySTM = true)
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncCheckFinish))
        , m_result{result}
        , m_notifySTM{notifySTM}
    {
    }
    Bool getResult() const
    {
        return m_result;
    }
    Bool getNotifySTM() const
    {
        return m_notifySTM;
    }

private:
    Bool m_result{true};
    Bool m_notifySTM{true};
};

class FuncParameterDecompress : public MessageFunc
{
public:
    explicit FuncParameterDecompress(const String& zipPath, bool notifySTM)
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncDecompress))
        , m_zipPath{zipPath}
        , m_notifySTM{notifySTM}
    {
    }

    String getZipPath() const
    {
        return m_zipPath;
    }

    Bool isNotifySTM() const
    {
        return m_notifySTM;
    }

private:
    String m_zipPath{};
    Bool m_notifySTM{false};
};

class FuncParameterInstallNewParamReq : public MessageFunc
{
public:
    explicit FuncParameterInstallNewParamReq(SeqId seqId, const String& pkgPath)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kParameterFuncInstall), seqId)
        , m_pkgPath{pkgPath}
    {
    }

    String getPackagePath() const
    {
        return m_pkgPath;
    }

private:
    String m_pkgPath{""};
};

class FuncParameterInstallNewParamRes : public MessageFunc
{
public:
    explicit FuncParameterInstallNewParamRes(SeqId seqId, Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kParameterFuncInstall), seqId)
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

class FuncParameterRollbackReq : public MessageFunc
{
public:
    explicit FuncParameterRollbackReq(SeqId seqId)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kParameterFuncRollback), seqId)
    {
    }

private:
};

class FuncParameterRollbackRes : public MessageFunc
{
public:
    explicit FuncParameterRollbackRes(SeqId seqId, Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kParameterFuncRollback), seqId)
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

class FuncParameterFinishReq : public MessageFunc
{
public:
    explicit FuncParameterFinishReq(SeqId seqId)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kParameterFuncFinish), seqId)
    {
    }

private:
};

class FuncParameterFinishRes : public MessageFunc
{
public:
    explicit FuncParameterFinishRes(SeqId seqId, Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kParameterFuncFinish), seqId)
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

class FuncParameterInstallPkgCheckInd : public MessageFunc
{
public:
    FuncParameterInstallPkgCheckInd()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncInstallPkgCheck))
    {
    }
};

class FuncParameterBackupPkgCheckInd : public MessageFunc
{
public:
    FuncParameterBackupPkgCheckInd()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncBackupPkgCheck))
    {
    }
};

class FuncParameterRecoveryPkgInd : public MessageFunc
{
public:
    FuncParameterRecoveryPkgInd()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kParameterFuncRecoveryPkg))
    {
    }
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
