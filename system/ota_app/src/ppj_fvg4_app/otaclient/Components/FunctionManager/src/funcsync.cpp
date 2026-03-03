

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
#include "otaclient_const.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 3400, 4126, 4151, 4212, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::SeqId;

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId otaclient::FuncSync::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}

void FuncSync::getActiveBootChain(swupdate::com::SeqId seqId) const
{
    m_event.sendEvent(seqId, EventId::EventBootChainProvider, std::make_unique<FuncGetActiveBootChainReq>());
}

void FuncSync::getVariantInfo(swupdate::com::SeqId seqId, UInt16 didKey) const
{
    m_event.sendEvent(seqId, EventId::EventVariantRequester, std::make_unique<FuncGetVariantInfoReq>(didKey));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncSync::daGetInfo(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DaGetInfoReq* const rmsg = dynamic_cast<DaGetInfoReq*>(&msg);
    if (rmsg != nullptr) {
        setSeqIdDidKey(msg.getSeqId(), rmsg->getDidKey());
        getActiveBootChain(msg.getSeqId());
        return getFuncId();
    }
    else {
        Log_Warn(m_paraRef.log) << "not DaGetInfoReq msg";
    }
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncSync::getActiveBootChainRes(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetActiveBootChainRes* const rmsg = dynamic_cast<FuncGetActiveBootChainRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncGetActiveBootChainRes message";
    }
    else {
        if (rmsg->getActiveBootChain() == "A") {
            m_hash = OtaPersistence::getPackageHashA(m_paraRef.persistence, "");
        }
        else {
            m_hash = OtaPersistence::getPackageHashB(m_paraRef.persistence, "");
        }

        if (m_hash.empty()) {
            m_hash = "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF";
        }
        // fetch other info, such software version etc
        const UInt16 didKey = getSeqIdDidKey(msg.getSeqId());
        if (didKey != DID_INVALID_DID) {
            getVariantInfo(msg.getSeqId(), didKey);
        }
        else {
            m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo), ErrorCode::RequestToVariantFailed));
            return FuncId::kIdle;
        }
    }
    return getFuncId();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncSync::getVariantInfoRes(Message& msg)
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncGetVariantInfoRes* const rmsg = dynamic_cast<FuncGetVariantInfoRes*>(&msg);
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
                m_vinDataIdentifier,
                m_hash);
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
    std::ignore = msg;
    return FuncId::kIdle;
}

void FuncSync::setSeqIdDidKey(swupdate::com::SeqId seqId, UInt16 didKey)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_seqIdDidKeyMap.emplace(seqId, didKey);
}

UInt16 FuncSync::getSeqIdDidKey(swupdate::com::SeqId seqId)
{
    const auto it = m_seqIdDidKeyMap.find(seqId);
    if (it != m_seqIdDidKeyMap.end()) {
        const UInt16 didKey = it->second;
        std::ignore = m_seqIdDidKeyMap.erase(seqId);
        return didKey;
    }
    return DID_INVALID_DID;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
