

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

/// @file         src/app/otaclient/Components/SecurityRequester/src/securityrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "securityrequester.hpp"

#include <unistd.h>

#include "commonconst.hpp"
#include "componentParameterRef.hpp"
#include "event.hpp"
#include "eventinfo.hpp"
#include "eventservice.hpp"
#include "message_security.hpp"
#include "messageid.hpp"
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

SecurityRequester::SecurityRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr))
    , m_paraRef{paraRef}
{
    registerEventCallback(MsgId::kSecurityCheck,
                          std::bind(&SecurityRequester::funcSecurityCheckReq, this, std::placeholders::_1));
}
void SecurityRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}
void SecurityRequester::stop()
{
    EventService::stop();
}

void SecurityRequester::funcSecurityCheckReq(Message& msg)
{
    STUB;
    std::ignore = msg;
    // bool hasError{true};

    /*   const SecurityCheckReq* const reqMsg = dynamic_cast<SecurityCheckReq*>(&msg);
       if (reqMsg != nullptr) {
           Log_Info(m_paraRef.log) << "Use ServiceInterface GetHash():" << reqMsg->packagePath();

           gethashrequest hashrequest{hashalgorithm::SHA_256, reqMsg->packagePath()};

           const Vector<UInt8> hash_vec = m_SigVerify.GetHash(hashrequest).hashValue;

           std::stringstream ss;
           for (auto& item : hash_vec) {
               ss << std::hex << static_cast<UInt32>(item);
           }
           Log_Info(m_paraRef.log) << "Hash:" << ss.str();

           rsaverifyrequest rsarequest_hex{
               rsa_public_key_list::SECURE_FLASH_PUB_KEY,
               rsaalrorithm::RSA_3072,
               hash_vec,
               reqMsg->sigVec()};

           auto result = m_SigVerify.RsaVerify(rsarequest_hex);

           if (result == crypresult::SUCCESS) {
               Log_Info(m_paraRef.log) << "Verify Success";
               getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(true, reqMsg->getType()));
               return;
           }
       }
       Log_Info(m_paraRef.log) << "Verify Failed";
       if (reqMsg != nullptr) {
           getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(false, reqMsg->getType()));
       }
       */
    return;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
