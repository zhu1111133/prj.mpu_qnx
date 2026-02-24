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

/// @file         src/app/otaclient/Components/SecRequester/src/SecRequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include <fstream>
#include "SecRequester.hpp"
#include "message_fun.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"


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

SecRequester::SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "SecRequester"}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create SecRequester";
    registerEventCallback(MsgId::kFuncGetActiveBootChain, std::bind(&SecRequester::SignatureVerification, this, std::placeholders::_1));
 }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::SignatureVerification(Message& msg) 
{

}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
