//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      UcmTriggerReceiver.cpp
/// @brief     Declaration/Definition of UcmTriggerReceiver
/// @author    Sabir mandal
//====================================================================================
#include "em/UcmTriggerReceiver.hpp"
#include "log/ILog.hpp"
#include "config/Loader.hpp"
#include "cfgldr/IFunctionDependencies.hpp"
#include "ara/core/string.h"
#include "utils/PrimaryConfig.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "UnrecoverableStateAccessor.hpp"

using namespace bosch::vrte::ucm::ipc;

namespace exm
{

namespace em
{

UcmTriggerReceiver::UcmTriggerReceiver(mfe::ManifestFrontEnd& mfe_)
        : utils::IThread(), mfe(mfe_), isInitialized(false), listenerThread(), shouldStop(false), m_isUCMRollbackFail(false)
{
    using namespace bosch::vrte::ucm::ipc;
    auto callback = [&](const Message::Action act, const Message::UpdateContext updateCtx, const lib::fun::string& swc) -> bool
    {
        log::Log(Severity::INFO, "UCM IPC event arrived in callback.");
        return exm_reparse(act, updateCtx, swc.c_str());
    };

    server = std::make_unique<IPC_Server>("UCMS_IPC_EXM_SOCKET", std::move(callback));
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

    server->stop_listen();
    shouldStop.store(true);
}

void UcmTriggerReceiver::routine()
{
    log::Log(Severity::INFO, "Going to listen for events on UCM IPC");

    if (!shouldStop.load())
    {
        IPC_ErrorCode retErrCode = server->listen();
        if (IPC_ErrorCode::kOk != retErrCode)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("UcmTriggerReceiver::routine error: %s)", error_message(retErrCode)));

            log::Log(Severity::ERROR, log_message.AsStr());
        }

        // [SWS_EM_EXT_100113]
        if (m_isUCMRollbackFail)
        {
            log::Log(
                    Severity::INFO,
                    "UcmTriggerReceiver::ReportUnrecoverableStateToPHM is reporting unrecoverable state kNoExmConfiguration  ...");
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(exm::psc::ProcessStateClientErrc::kNoExmConfiguration);
            m_isUCMRollbackFail = false;
        }
    }

    log::Log(Severity::INFO, "UcmTriggerReceiver::routine terminated !!!!");
}

bool UcmTriggerReceiver::exm_reparse(const Message::Action act, const Message::UpdateContext updateCtx, const ara::core::StringView& msg)
{
    exm::log::MessageString log_message;
    static_cast<void>(
            log_message.TryPrintIntoAsFarAsPossible("ExM message swc : '%s', action: '%s')", msg.data(), Message::action_cstr(act)));

    log::Log(Severity::INFO, log_message.AsStr());

    bool result = false;

    config::Loader configLoader(mfe);
    if (configLoader.Configure() == StdReturnType::OK)
    {
        exm::log::MessageString logMessageReparsed;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Reparsed ExM message swc: '%s', action: '%s'", msg.data(), Message::action_cstr(act)));

        log::Log(Severity::INFO, logMessageReparsed.AsStr());
        result = true;
    }
    else
    {
        // [SWS_EM_EXT_100113] Action::KUpdate with UpdateContext::kRollback failed
        if ((Message::Action::kUpdate == act) && (Message::UpdateContext::kRollback == updateCtx))
        {
            m_isUCMRollbackFail = true;
            server->stop_listen();
        }

        exm::log::MessageString logMessageFail;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "Fail to reparse message swc : '%s ', action: %s'", msg.data(), Message::action_cstr(act)));

        log::Log(Severity::ERROR, logMessageFail.AsStr());

        result = false;
    }

    return result;
}

StdReturnType UcmTriggerReceiver::cancel()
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

} // namespace em
} // namespace exm
