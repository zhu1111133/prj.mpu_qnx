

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
#include "message_da.hpp"
#include "message_stm.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::SeqId;

FuncId otaclient::FuncSync::proc(Message& msg)
{
    auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}

FuncId FuncSync::daGetInfo(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaGetInfoReq* rmsg = dynamic_cast<DaGetInfoReq*>(&msg);
    if (rmsg != nullptr) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventVariantRequester, std::make_unique<FuncGetVariantInfoReq>(rmsg->getDidKey()));
        return getFuncId();
    }
    else {
        Log_Warn(m_paraRef.log) << "not DaGetInfoReq msg";
    }
    return FuncId::kIdle;
}

FuncId FuncSync::getVariantInfoRes(Message& msg)
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        FuncGetVariantInfoRes* rmsg = dynamic_cast<FuncGetVariantInfoRes*>(&msg);
        if (rmsg != nullptr) {
            m_softwareVersionNumber = rmsg->getSoftwareVersionNumber();
            m_hardwareNumber = rmsg->getHardwareNumber();
            m_bootSoftwareIdentification = rmsg->getBootSoftwareIdentification();
            m_serialNumber = rmsg->getSerialNumber();
            m_supplierIdentifier = rmsg->getSupplierIdentifier();
            m_sparePartNumber = rmsg->getSparePartNumber();
            m_logisticSoftwarePartNumber = rmsg->getLogisticSoftwarePartNumber();
            m_vinDataIdentifier = rmsg->getVinDataIdentifier();

            std::unique_ptr<DaGetInfoRes> msgPtr = std::make_unique<DaGetInfoRes>(
                rmsg->getDidKey(),
                m_softwareVersionNumber,
                m_hardwareNumber,
                m_bootSoftwareIdentification,
                m_serialNumber,
                m_sparePartNumber,
                m_supplierIdentifier,
                m_logisticSoftwarePartNumber,
                m_vinDataIdentifier);
            m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::move(msgPtr));
        }
        else {
            Log_Warn(m_paraRef.log) << "not FuncGetVariantInfoRes msg";
        }
    }
    else {
        m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo), ErrorCode::RequestToVariantFailed));
        return FuncId::kIdle;
    }
    return FuncId::kIdle;
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FuncId FuncSync::ucmmReset(const Message& msg)
{
    static_cast<void>(msg);
    return FuncId::kIdle;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
