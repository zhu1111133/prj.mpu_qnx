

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

/// @file         src/app/Ucm/Common/messagevmstate.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MESSAGEVMSTATE_HPP
#define MESSAGEVMSTATE_HPP

#include <vector>

#include "message.hpp"
#include "messageinfo.hpp"
#include "pkginfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageVmState : public Message
{
public:
    explicit MessageVmState(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageVmState(const MessageVmState&) = default;
    /// Move Semantics
    MessageVmState(MessageVmState&& that) noexcept = delete;
    /// Copy Semantics
    MessageVmState& operator=(const MessageVmState& that) = default;
    /// Move Semantics
    MessageVmState& operator=(MessageVmState&&) = delete;
    ~MessageVmState() override {} /*PRQA S 2635, 0204 EOF*/
};

class VmStateInitReq : public MessageVmState
{
public:
    /// Default constructor.
    VmStateInitReq()
        : MessageVmState(MessageInfo(MsgType::kPrcReq, MsgId::kVmStateInit))
    {
    }
};

class VmStateInitRes : public MessageVmState
{
public:
    /// Default constructor.
    VmStateInitRes(const String& component, Bool initDone)
        : MessageVmState(MessageInfo(MsgType::kPrcRes, MsgId::kVmStateInit))
        , m_component{component}
        , m_initDone{initDone}
    {
    }

    String getComponent() const { return m_component; }
    Bool getInitDone() const { return m_initDone; }

private:
    String m_component;
    Bool m_initDone;
};

class VmStateDeinitReq : public MessageVmState
{
public:
    /// Default constructor.
    VmStateDeinitReq()
        : MessageVmState(MessageInfo(MsgType::kPrcReq, MsgId::kVmStateDeinit))
    {
    }
};

class VmStateDeinitRes : public MessageVmState
{
public:
    /// Default constructor.
    VmStateDeinitRes(const String& component, Bool deInitDone)
        : MessageVmState(MessageInfo(MsgType::kPrcRes, MsgId::kVmStateDeinit))
        , m_component{component}
        , m_deInitDone{deInitDone}
    {
    }

    String getComponent() const { return m_component; }
    Bool getDeinitDone() const { return m_deInitDone; }

private:
    String m_component;
    Bool m_deInitDone;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGEVMSTATE_HPP
