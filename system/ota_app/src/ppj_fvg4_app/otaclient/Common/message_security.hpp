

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

/// @file         src/app/otaclient/Common/message_security.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_SECURITY_HPP
#define MESSAGE_SECURITY_HPP
#include "message.hpp"
#include "messageinfo.hpp"
#include "pkginfo.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2008, 2504, 2506, 2524, 2659 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2659 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageSecurity : public Message
{
public:
    explicit MessageSecurity(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }

    /// Copy Semantics
    MessageSecurity(const MessageSecurity& that) = default;
    /// Move Semantics
    MessageSecurity(MessageSecurity&& that) noexcept = delete;
    /// Copy Semantics
    MessageSecurity& operator=(const MessageSecurity& that) = default;
    /// Move Semantics
    MessageSecurity& operator=(MessageSecurity&&) = delete;
    ~MessageSecurity() override = default; /*PRQA S 0204 EOF*/
};

using SecurityUpdateType = enum class UpdateType : uint8_t {
    kOTA = 0x00U,
    kDOIP = 0x01U,
};

class SecurityCheckReq : public MessageSecurity
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    SecurityCheckReq(String package_path, Vector<UInt8> sig_vec, SecurityUpdateType type)
        : MessageSecurity{MessageInfo(MsgType::kPrcReq, MsgId::kSecurityCheck)}
        , m_packagePath(std::move(package_path))
        , m_sigVec(std::move(sig_vec))
        , m_type{type}
    {
    }

public:
    String packagePath() const
    {
        return m_packagePath;
    }
    void setpackagePath(const String& mPackagePath)
    {
        m_packagePath = mPackagePath;
    }

    void sigVec() && = delete;
    const Vector<UInt8>& sigVec() const&
    {
        return m_sigVec;
    }
    void setSigVec(const Vector<UInt8>& mSigVec)
    {
        m_sigVec = mSigVec;
    }
    SecurityUpdateType getType() const
    {
        return m_type;
    }
    void setType(SecurityUpdateType type)
    {
        m_type = type;
    }

private:
    String m_packagePath{""};
    Vector<UInt8> m_sigVec{};
    SecurityUpdateType m_type{SecurityUpdateType::kOTA};
};

class SecurityCheckRes : public MessageSecurity
{
public:
    SecurityCheckRes(Bool result, SecurityUpdateType type, const String& hash)
        : MessageSecurity{MessageInfo(MsgType::kPrcRes, MsgId::kSecurityCheck)}
        , m_result{result}
        , m_type{type}
        , m_hash{hash}
    {
    }
    Bool result() const
    {
        return m_result;
    }

    SecurityUpdateType getType() const
    {
        return m_type;
    }
    void setType(SecurityUpdateType type)
    {
        m_type = type;
    }
    String getHash() const
    {
        return m_hash;
    }

private:
    Bool m_result{false};
    SecurityUpdateType m_type{SecurityUpdateType::kOTA};
    String m_hash;
};

class SecurityLifeCycleReq : public MessageSecurity
{
public:
    SecurityLifeCycleReq()
        : MessageSecurity{MessageInfo(MsgType::kPrcReq, MsgId::kSecurityLifeCycle)}
    {
    }

public:
};
class SecurityLifeCycleRes : public MessageSecurity
{
public:
    explicit SecurityLifeCycleRes(Bool isSeries)
        : MessageSecurity{MessageInfo(MsgType::kPrcRes, MsgId::kSecurityLifeCycle)}
        , m_isSeriesLifeCycle{isSeries}
    {
    }
    Bool isSeriesLifeCycle() const
    {
        return m_isSeriesLifeCycle;
    }

private:
    Bool m_isSeriesLifeCycle{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_SECURITY_HPP
