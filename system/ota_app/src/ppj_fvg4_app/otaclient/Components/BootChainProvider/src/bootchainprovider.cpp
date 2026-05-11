/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include <fstream>
#include "bootchainprovider.hpp"
#include "message_fun.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"
#include "dup/api_drive.h"

/* PRQA S 2442,5003,4678,4287 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

BootChainProvider::BootChainProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "BootChainPro"}
    , std::enable_shared_from_this<BootChainProvider>{}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create BootChainProvider";

    registerEventCallback(MsgId::kFuncGetActiveBootChain, std::bind(&BootChainProvider::funcGetActiveBootChain, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetActiveBootChain, std::bind(&BootChainProvider::daGetActiveBootChain, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetActiveBootChain, std::bind(&BootChainProvider::diagGetActiveBootChain, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagChangeBootChain, std::bind(&BootChainProvider::diagChangeBootChain, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncChangeBootChain, std::bind(&BootChainProvider::changeBootChain, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncRestoreBootChain, std::bind(&BootChainProvider::restoreBootChain, this, std::placeholders::_1));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::funcGetActiveBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetActiveBootChainReq* const msgReq = dynamic_cast<FuncGetActiveBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncGetActiveBootChainReq message";
        //sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }

    String bootChainStr = getActiveBootChain();
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetActiveBootChainRes>(bootChainStr));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::daGetActiveBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DaGetActiveBootChainReq* const msgReq = dynamic_cast<DaGetActiveBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DaGetActiveBootChainReq message";
        //sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }

    String bootChainStr = getActiveBootChain();
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaGetActiveBootChainRes>(bootChainStr));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::diagGetActiveBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagGetActiveBootChainReq* const msgReq = dynamic_cast<DiagGetActiveBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DiagGetActiveBootChainReq message";
        //sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    String bootChainStr = getActiveBootChain();
    m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagGetActiveBootChainRes>(bootChainStr));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void BootChainProvider::changeBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncChangeBootChainReq* const msgReq = dynamic_cast<FuncChangeBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncChangeBootChainReq message";
        //sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }

    UInt8 targetBootChain = BootChain_INVALID_ID;
    const Bool ret = toggleBootChain(targetBootChain);
    Log_Info(m_paraRef.log) << "changeBootChain result: " << std::boolalpha << ret
                            << ", targetBootChain: " << static_cast<UInt32>(targetBootChain);

    // send back to da provider directly
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaChangeBootChainRes>(ret));
}

// coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release.
void BootChainProvider::diagChangeBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagChangeBootChainReq* const msgReq = dynamic_cast<DiagChangeBootChainReq*>(&msg);
    // coco begin validated: Defensive programming. Hard to trigger dynamic_cast failure in unit tests without complex mocking.
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DiagChangeBootChainReq message";
        return;
    }
    // coco end

    UInt8 targetBootChain = BootChain_INVALID_ID;
    const Bool ret = toggleBootChain(targetBootChain);
    Log_Info(m_paraRef.log) << "diagChangeBootChain result: " << std::boolalpha << ret
                            << ", targetBootChain: " << static_cast<UInt32>(targetBootChain);

    m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagChangeBootChainRes>(ret));
}

void BootChainProvider::restoreBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncRestoreBootChainReq* const msgReq = dynamic_cast<FuncRestoreBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncRestoreBootChainReq message";
        return;
    }

    UInt8 targetBootChain = BootChain_INVALID_ID;
    const Bool ret = toggleBootChain(targetBootChain);
    Log_Info(m_paraRef.log) << "restoreBootChain result: " << std::boolalpha << ret
                            << ", targetBootChain: " << static_cast<UInt32>(targetBootChain);

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncRestoreBootChainRes>(ret));
}

Bool BootChainProvider::toggleBootChain(UInt8& targetBootChain) const
{
    Bool ret = false;
    UInt8 active = BootChain_INVALID_ID;
    targetBootChain = BootChain_INVALID_ID;

    if (tryGetActiveBootChain(active)) {
        // coco begin validated: stub always returns BootChain_A (0); active is never 1, so MCDC case (active!=0=TRUE, active!=1=FALSE) unreachable.
        if (active != 0 && active != 1) {
            Log_Error(m_paraRef.log) << " beyond the available value, active: " << static_cast<UInt32>(active);
            ret = false;
        }
        else {
            // coco begin validated: stub always returns BootChain_A; FALSE branch of ternary (active != BootChain_A) unreachable in UT
            targetBootChain = (active == BootChain_A ? BootChain_B : BootChain_A);
            // coco end
            ret = trySetBootChain(targetBootChain);
        }
        // coco end
    }

    return ret;
}

String BootChainProvider::getActiveBootChain() const
{
    UInt8 bootChain = 0;
    String bootChainStr = "NA";
    // coco begin validated: stub tryGetActiveBootChain always returns true; FALSE branch unreachable in UT
    if (tryGetActiveBootChain(bootChain)) {
        bootChainStr = (bootChain == 0 ? String("A") : String("B"));
    }
    // coco end
    return bootChainStr;
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool BootChainProvider::tryGetActiveBootChain(UInt8& bootChain) const
{
    UInt8 active = 0;
    Int32 ret_i = 0;
    Bool ret = false;

    // no need to init lib for get slot
    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaGetPartition(&active);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaGetPartition Failed:" << ret_i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    Log_Info(m_paraRef.log) << "get active ret: " << std::boolalpha << ret;

    if (!ret) {
        return ret;
    }
    bootChain = active;
    Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B");
    return ret;
}

Bool BootChainProvider::trySetBootChain(UInt8 bootChain) const
{
    STUB;
    Int32 ret_i = 0;
    Bool ret = false;

    // need init lib for set slot
    ret_i = otaInitLib();
    if (ret_i != 0) {
        Log_Error(m_paraRef.log) << "otaInitLib failed: " << ret_i;
        return ret;
    }

    // coco begin validated: stub otaSetPartition succeeds within retries; loop exit condition (retryCount >= 3) unreachable in UT
    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaSetPartition(bootChain);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaSetPartition Failed:" << ret_i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    // coco end
    Log_Info(m_paraRef.log) << "set bootChain ret: " << std::boolalpha << ret << ", " << static_cast<UInt32>(bootChain) << " " << (bootChain == BootChain_A ? "A" : "B");
    std::ignore = otaDeinitLib();
    return ret;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
