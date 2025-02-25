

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

class MessageSecurity : public Message
{
public:
    explicit MessageSecurity(const MessageInfo& msgInfo)
        : Message(msgInfo)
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

class SecHashValueGetReq : public MessageSecurity
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    explicit SecHashValueGetReq(const String& package_path)
        : MessageSecurity(MessageInfo(MsgType::kPrcReq, MsgId::kSecurityHashCal))
        , m_packagePath(package_path)
    {
    }

public:
    const String& getPackagePath() const
    {
        return m_packagePath;
    }

private:
    String m_packagePath{""};
};

class SecHashValueGetRes : public MessageSecurity
{
public:
    SecHashValueGetRes(const String& hash, const String& checkFilePath)
        : MessageSecurity(MessageInfo(MsgType::kPrcRes, MsgId::kSecurityHashCal))
        , m_hash{hash}
        , m_checkFilePath{checkFilePath}

    {
    }
    const String& getcheckFilePath() const
    {
        return m_checkFilePath;
    }
    const String& getHash() const
    {
        return m_hash;
    }

private:
    String m_hash{};
    String m_checkFilePath{};
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_SECURITY_HPP
