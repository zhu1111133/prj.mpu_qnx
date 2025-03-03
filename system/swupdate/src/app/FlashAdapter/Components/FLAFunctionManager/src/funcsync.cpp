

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/funcsync.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcsync.hpp"
#include "event.hpp"
#include "message_fun.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::SeqId;

FuncId FuncSync::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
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
FuncId FuncSync::daGetInfo(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventVariantRequester, std::make_unique<FuncGetVariantInfoReq>());
    return changeSts(StsId::kSyncVariantInfo);
}

FuncId FuncSync::getVariantInfoRes(Message& msg)
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncGetVariantInfoRes* const funcGetVariantInfoRes = dynamic_cast<FuncGetVariantInfoRes*>(&msg);
        if (funcGetVariantInfoRes != nullptr) {
            m_softwareVersionNumber = funcGetVariantInfoRes->getSoftwareVersionNumber();
            m_hardwareNumber = funcGetVariantInfoRes->getHardwareNumber();
            m_serialNumber = funcGetVariantInfoRes->getSerialNumber();
            m_supplierIdentifier = funcGetVariantInfoRes->getSupplierIdentifier();
            m_sparePartNumber = funcGetVariantInfoRes->getSparePartNumber();
        }
        else {
            Log_Warn(m_paraRef.log) << "not FuncGetVariantInfoRes msg";
        }
    }
    else {
        //        m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo), ErrorCode::RequestToVariantFailed));
        return changeSts(StsId::kIdle);
    }
    // read mcu bootloader version
    m_event.sendEvent(msg.getSeqId(), EventId::EventMCUInfoRequester, std::make_unique<FuncGetMCUInfoReq>());
    return changeSts(StsId::kSyncMcuInfo);
}

FuncId FuncSync::getMCUInfoRes(const Message& msg)
{
    std::ignore = msg;
    //    auto msgPtr = std::make_unique<DaGetInfoRes>(
    //        m_softwareVersionNumber,
    //        m_hardwareNumber,
    //        m_bootSoftwareIdentification,
    //        m_serialNumber,
    //        m_sparePartNumber,
    //        m_supplierIdentifier);
    //    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::move(msgPtr));
    return changeSts(StsId::kIdle);
}
}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
