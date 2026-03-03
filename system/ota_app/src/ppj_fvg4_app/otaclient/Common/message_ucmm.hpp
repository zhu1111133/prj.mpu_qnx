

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

/// @file         src/app/otaclient/Common/message_ucmm.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_UCMM_HPP
#define MESSAGE_UCMM_HPP
#include "message.hpp"
#include "messageinfo.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2504, 2506, 2524, 2659 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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

class MessageUcmm : public Message
{
public:
    explicit MessageUcmm(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

class UcmmVehiclePackageTransferReq : public MessageUcmm
{
public:
    UcmmVehiclePackageTransferReq()
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmVehiclePackageTransfer)}
    {
    }
};

class UcmmVehiclePackageTransferRes : public MessageUcmm
{
public:
    UcmmVehiclePackageTransferRes()
        : MessageUcmm{MessageInfo(MsgType::kPrcRes, MsgId::kUcmmVehiclePackageTransfer)}
    {
    }
};

class UcmmSoftwarePackageTransferReq : public MessageUcmm /*PRQA S 0204 EOF*/
{
public:
    explicit UcmmSoftwarePackageTransferReq(const String& name)
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmSoftwarePackageTransfer)}
        , m_SoftwarePackageName{name}
    {
    }
    String getSoftwarePackageName() const
    {
        return m_SoftwarePackageName;
    }

private:
    String m_SoftwarePackageName;
};

class UcmmSoftwarePackageTransferRes : public MessageUcmm
{
public:
    UcmmSoftwarePackageTransferRes()
        : MessageUcmm{MessageInfo(MsgType::kPrcRes, MsgId::kUcmmSoftwarePackageTransfer)}
    {
    }
};

class UcmmStartUpdatingReq : public MessageUcmm
{
public:
    UcmmStartUpdatingReq()
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmStartUpdating)}
    {
    }
};

class UcmmStartUpdatingRes : public MessageUcmm
{
public:
    UcmmStartUpdatingRes()
        : MessageUcmm{MessageInfo(MsgType::kPrcRes, MsgId::kUcmmStartUpdating)}
    {
    }
};

class UcmmUpdateFinishReq : public MessageUcmm
{
public:
    explicit UcmmUpdateFinishReq(Bool result, Bool needGetErrorCode = false)
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmUpdateFinish)}
        , m_result{result}
        , m_needGetErrorCode{needGetErrorCode}
    {
    }

    Bool getResult() const
    {
        return m_result;
    }

    Bool needGetErrorCode() const
    {
        return m_needGetErrorCode;
    }

private:
    Bool m_result;
    Bool m_needGetErrorCode;
};

class UcmmUpdateFinishRes : public MessageUcmm
{
public:
    UcmmUpdateFinishRes()
        : MessageUcmm{MessageInfo(MsgType::kPrcRes, MsgId::kUcmmUpdateFinish)}
    {
    }
};

class UcmmCancellingUpdateReq : public MessageUcmm
{
public:
    UcmmCancellingUpdateReq()
        : MessageUcmm{MessageInfo(MsgType::kPrcReq, MsgId::kUcmmCancellingUpdate)}
    {
    }
};

class UcmmCancellingUpdateRes : public MessageUcmm
{
public:
    UcmmCancellingUpdateRes()
        : MessageUcmm{MessageInfo(MsgType::kPrcRes, MsgId::kUcmmCancellingUpdate)}
    {
    }
};

class UcmmCancelAsRevertInd : public MessageUcmm
{
public:
    UcmmCancelAsRevertInd()
        : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmCancelAsRevert)}
    {
    }
};

class UcmmCancelAsRollbackInd : public MessageUcmm
{
public:
    UcmmCancelAsRollbackInd()
        : MessageUcmm{MessageInfo(MsgType::kEvtInd, MsgId::kUcmmCancelAsRollback)}
    {
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_UCMM_HPP
