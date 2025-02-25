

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

class MessageSecurity : public Message
{
public:
    MessageSecurity(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageSecurity(const MessageSecurity& that)
        : Message(that)
    {
    }
    /// Move Semantics
    MessageSecurity(MessageSecurity&& that) noexcept = delete;
    /// Copy Semantics
    MessageSecurity& operator=(const MessageSecurity& that)
    {
        if (this == &that) return *this;
        *this = that;
        return *this;
    }
    /// Move Semantics
    MessageSecurity& operator=(MessageSecurity&&) = delete;
};

using SecurityUpdateType = enum class UpdateType : uint8_t {
    kOTA = 0x00U,
    kDOIP = 0x01U,
    kRecovery = 0x02U,
};

class SecurityCheckReq : public MessageSecurity
{
public:
    SecurityCheckReq(String package_path, Vector<UInt8> sig_vec, SecurityUpdateType type)
        : MessageSecurity(MessageInfo(MsgType::kPrcReq, MsgId::kSecurityCheck))
        , m_packagePath{package_path}
        , m_sigVec{sig_vec}
        , m_type{type}
    {
    }

public:
    const String& packagePath() const
    {
        return m_packagePath;
    }
    void setpackagePath(const String& mPackagePath)
    {
        m_packagePath = mPackagePath;
    }
    const Vector<UInt8>& sigVec() const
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
    SecurityCheckRes(Bool result, SecurityUpdateType type)
        : MessageSecurity(MessageInfo(MsgType::kPrcRes, MsgId::kSecurityCheck))
        , m_result{result}
        , m_type{type}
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

private:
    Bool m_result{false};
    SecurityUpdateType m_type{SecurityUpdateType::kOTA};
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_SECURITY_HPP
