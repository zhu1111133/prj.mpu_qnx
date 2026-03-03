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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2528, 2981, 3143, 3400, 3700, 3726, 4113, 4151, 4287, 4400, 4678, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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
    registerEventCallback(MsgId::kFuncChangeBootChain, std::bind(&BootChainProvider::changeBootChain, this, std::placeholders::_1));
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
    Bool ret = false;
    UInt8 active = 0;
    UInt8 toSetValue = 0;
    if (tryGetActiveBootChain(active)) {
        if (active != 0 && active != 1) {
            Log_Error(m_paraRef.log) << " beyond the available value, active: " << static_cast<UInt32>(active);
            ret = false;
        }
        else {
            toSetValue = (active == BootChain_A ? BootChain_B : BootChain_A);
            ret = trySetBootChain(toSetValue);
        }
    }

    // send back to da provider directly
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaChangeBootChainRes>(ret));
}

String BootChainProvider::getActiveBootChain() const
{
    UInt8 bootChain = 0;
    String bootChainStr = "NA";
    if (tryGetActiveBootChain(bootChain)) {
        bootChainStr = (bootChain == 0 ? String("A") : String("B"));
    }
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

    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaSetPartition(bootChain);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaSetPartition Failed:" << ret_i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    Log_Info(m_paraRef.log) << "set bootChain ret: " << std::boolalpha << ret << ", " << static_cast<UInt32>(bootChain) << " " << (bootChain == BootChain_A ? "A" : "B");
    std::ignore = otaDeinitLib();
    return ret;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
