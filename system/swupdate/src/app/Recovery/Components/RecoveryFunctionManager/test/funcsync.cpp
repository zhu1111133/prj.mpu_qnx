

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcsync.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcsync.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_web.hpp"
#include "message_stm.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::SeqId;

FuncId otaclient::FuncSync::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        auto funcMap = m_stsMap[m_stsId];
        if (funcMap.count(msgId) != 0UL) {
            return funcMap[msgId](msg);
        }
        else {
            return funcMap[MsgId::kError](msg);
        }
    }
}

FuncId FuncSync::changeSts(const FuncSync::StsId stsId)
{
    m_stsId = stsId;
    if (stsId == StsId::kIdle) {
        return FuncId::kIdle;
    }
    else {
        return getFuncId();
    }
}

FuncId FuncSync::daGetReady(Message& msg)
{
    getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncCheckModeReq>());
    return changeSts(StsId::kStmMode);
}

FuncId FuncSync::daGetInfo(Message& msg)
{
    getEvent().sendEvent(msg.getSeqId(), EventId::EventVariantRequester, std::make_unique<FuncGetVariantInfoReq>());
    return changeSts(StsId::kSyncVariantInfo);
}

FuncId FuncSync::getVariantInfoRes(Message& msg)
{
    if (!msg.isError()) {
        FuncGetVariantInfoRes& funcGetVariantInfoRes = static_cast<FuncGetVariantInfoRes&>(msg);
        m_softwareVersionNumber = funcGetVariantInfoRes.getSoftwareVersionNumber();
        m_hardwareNumber = funcGetVariantInfoRes.getHardwareNumber();
        m_bootSoftwareIdentification = funcGetVariantInfoRes.getBootSoftwareIdentification();
        m_serialNumber = funcGetVariantInfoRes.getSerialNumber();
        m_supplierIdentifier = funcGetVariantInfoRes.getSupplierIdentifier();
        m_sparePartNumber = funcGetVariantInfoRes.getSparePartNumber();
    }
    else {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo), ErrorCode::RequestToVariantFailed));
        return changeSts(StsId::kIdle);
    }
    // read mcu bootloader version
    getEvent().sendEvent(msg.getSeqId(), EventId::EventMCUInfoRequester, std::make_unique<FuncGetMCUInfoReq>());
    return changeSts(StsId::kSyncMcuInfo);
}

FuncId FuncSync::getMCUInfoRes(Message& msg)
{
    std::ignore = msg;
    auto msgPtr = std::make_unique<DaGetInfoRes>(
        m_softwareVersionNumber,
        m_hardwareNumber,
        m_bootSoftwareIdentification,
        m_serialNumber,
        m_sparePartNumber,
        m_supplierIdentifier);
    getEvent().sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::move(msgPtr));
    return changeSts(StsId::kIdle);
}

FuncId FuncSync::ucmmReset(Message& msg)
{
    std::ignore = msg;
    return FuncId::kIdle;
}

FuncId FuncSync::getStmCheckModeRes(Message& msg)
{
    std::ignore = msg;
    FuncCheckModeRes& funcCheckModeRes = static_cast<FuncCheckModeRes&>(msg);
    getEvent().sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaGetReadyRes>(funcCheckModeRes.getReady()));
    return FuncId::kIdle;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
