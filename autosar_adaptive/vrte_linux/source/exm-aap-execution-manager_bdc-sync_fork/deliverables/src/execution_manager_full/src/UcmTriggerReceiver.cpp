//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      UcmTriggerReceiver.cpp
/// @brief     Declaration/Definition of UcmTriggerReceiver
/// @author    Sabir mandal
//=============================================================================
#include "em/UcmTriggerReceiver.hpp"
#include "log/ILog.hpp"
#include "config/Loader.hpp"
#include "ucm/lib/ipc/ipc_client.h"
#include "cfgldr/IFunctionDependencies.hpp"

namespace exm
{

namespace em
{

UcmTriggerReceiver::UcmTriggerReceiver(mfe::ManifestFrontEnd& mfe_):
utils::IThread(),
mfe(mfe_),
isInitialized(false),
listenerThread()
{
   
}

UcmTriggerReceiver::~UcmTriggerReceiver()
{
    // Intentionally empty
}

StdReturnType UcmTriggerReceiver::PollUcmMsgQueue()
{
    StdReturnType result = StdReturnType::OK;

    const char* const name = "EM_UcmTriggerReceiver";

    if (listenerThread.create(*this, name) != StdReturnType::OK)
    {
        log::Log(Severity::INFO, "Fail to launch the thread for listen the events from UCM IPC");
        return StdReturnType::FATAL_ERROR;
    }
    isInitialized = true;
    
    return result;
}
void UcmTriggerReceiver::TerminateUcmMsgQueue()
{
    log::Log(Severity::INFO, "Terminating the message queue thread.. ");
    using namespace bosch::vrte::ucm::lib::ipc;

    EXM_Client client(43);
    IPC_Message kill = client.kill();
    // improve return value handling.
    static_cast<void>(client.send());
}

 void UcmTriggerReceiver::routine()
 {    
    log::Log(Severity::INFO, "Going to listen for events on UCM IPC");

    auto callback = [&](const EXM_Message::Action& act, const std::string& swc) -> bool
    {
        log::Log(Severity::INFO, "UCM IPC event arrived in callback.");
        return exm_reparse(act, swc);
    };

    EXM_Server server(std::move(callback));

    server.listen();

    log::Log(Severity::INFO, "UcmTriggerReceiver::routine terminated !!!!");
 }

 bool UcmTriggerReceiver::exm_reparse(const EXM_Message::Action& act, const std::string& msg)
{
    log::Log(Severity::INFO, "ExM message swc : '%s', action: '%s'", msg.c_str(), EXM_Message::action_cstr(act));

    bool result = false;

    config::Loader configLoader(mfe);
    if(configLoader.Configure() == StdReturnType::OK)
    {
        log::Log(Severity::INFO, "Reparsed ExM message swc : '%s', action: '%s'", msg.c_str(), EXM_Message::action_cstr(act));
        result = true;
    }
    else
    {
        log::Log(Severity::ERROR, "Fail to reparse message swc : '%s', action: '%s'", msg.c_str(), EXM_Message::action_cstr(act));
        result = false;
    }

    return result;
}

StdReturnType UcmTriggerReceiver::cancel() const
{
    log::Log(Severity::INFO, "UcmTriggerReceiver::cancel() starts...");
    if (!isInitialized)
    {
        log::Log(Severity::WARN, "Not possible to cancel, UCM thread is not started");
        return StdReturnType::GENERAL_ERROR;
    }

    TerminateUcmMsgQueue();

    return StdReturnType::OK;
}

 StdReturnType UcmTriggerReceiver::Join()
 {
     if (!isInitialized)
     {
         return StdReturnType::GENERAL_ERROR;
     }
     else if (listenerThread.join() != StdReturnType::OK)
     {
         return StdReturnType::GENERAL_ERROR;
     }
     else
     {
         // Nothing to do
     }

     isInitialized = false;

     return StdReturnType::OK;
 }

}
}