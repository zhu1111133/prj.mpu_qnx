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
/// @file      FuncGroupController.cpp
/// @brief     Declaration/Definition of FuncGroupController
/// @author    baetz
//====================================================================================
#include "fgctrl/FuncGroupController.hpp"
#include "fgctrl/FuncGroupRequest.hpp"
#include "log/Debug.hpp"
#include "log/Logger.hpp"
#include "log/ILog.hpp"
#include "utils/SerializeAdapter.hpp"
#include "utils/Types.hpp"
#include "UnrecoverableStateAccessor.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "utils/PmrTypes.hpp"
#include "ara/core/string.h"

#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers

#include <unistd.h>

namespace exm
{

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
FuncGroupController::FuncGroupController(
        IFuncGroup& funcGroupManager_,
        fga::IFuncGroupUniqueIdTranslator& translator_,
        msm::ISpecialStateTransitionCheck& itranscheck,
        rep::ICriticalError& errorReporter_,
        apl::IAppInstPropertiesAccessor& processAccessor_)
        : IFuncGroupNotificator(),
          utils::IThread(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          notificationHelper(errorReporter_),
          funcGroupManager(funcGroupManager_),
          translator(translator_),
          errorReporter(errorReporter_),
          machineStateManager(itranscheck),
          channel(),
          requestContainer(),
          readThread(),
          finishLoop(false),
          isInitialized(false),
          processAccessor(processAccessor_)
{
}

FuncGroupController::~FuncGroupController()
{
    Cancel();
    (void)Join();
    channel.Close();
}

// clang-format off
// This heap allocation occurs in the startup phase of exm-daemon therefore is accepted because it happens before MachineFG startup.
// clang-format on
StdReturnType FuncGroupController::StartWaitingForRequests()
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    // create the socket
    result = channel.Init("EXM_STM");

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as Init is an external functionality and cannot be forced to fail.Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupController::StartWaitingForRequests: Creation of the pipc channel has failed.");
        return result;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    else
    {
        // do nothing
    }

    // Init thread, start thread
    const char* name = "EM_FgControl";
    result = readThread.create(*this, name);
    if (result != StdReturnType::OK)
    {
        return result;
    }
    isInitialized = true;
    log::Log(Severity::CT_DEBUG, "FuncGroupController::StartWaitingForRequests successfully executed");
    return StdReturnType::OK;
}

FuncGroupRequest* FuncGroupController::FuncGroupStateChangedInternal(const FuncGroupId group)
{
    FuncGroupRequest* request = nullptr;
    StdReturnType result = requestContainer.GetRequest(group, &request);
    if ((result != StdReturnType::OK) || (nullptr == request))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FuncGroupController::FuncGroupStateChanged: Requested FG %ld not found.", static_cast<int32_t>(group)));

        log::Log(Severity::WARN, log_message.AsStr());
        return nullptr;
    }
    return request;
}

void FuncGroupController::FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state)
{
    FuncGroupRequest* request = FuncGroupStateChangedInternal(group);
    if (request != nullptr)
    {
        log::Log(Severity::CT_DEBUG, "FuncGroupController::FuncGroupStateChanged(_, _) successfully executed");
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        request->FuncGroupStateChanged(state, translator);
    }
}

void FuncGroupController::FuncGroupStateChanged(
        const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause)
{
    FuncGroupRequest* request = FuncGroupStateChangedInternal(group);
    if (request != nullptr)
    {
        log::Log(Severity::CT_DEBUG, "FuncGroupController::FuncGroupStateChanged(_, _, _) successfully executed");
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        request->FuncGroupStateChanged(state, translator, cause);
    }
}

void FuncGroupController::routine()
{
    while (!finishLoop.load())
    {
        static constexpr uint32_t TIMEOUT_WAIT_FOR_NEW_DATA = 10U;
        (void)channel.WaitForNewData(TIMEOUT_WAIT_FOR_NEW_DATA); // ignore the function return value

        // we verify if an overflow occured on the socket
        if (channel.QueuedMessagesOverflow() == true)
        {
            finishLoop.store(true);
            break;
        }

        while (channel.AnyMessageChanged())
        {
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            HandleIncomingMessages();
        }

        // Process all notifications.
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        notificationHelper.ProcessNotifications(*this);
    }
}

void FuncGroupController::HandleIncomingMessages()
{
    HandleStateRequests();

    bool nothing_special = true;
    for (auto& request : requestContainer)
    {
        FuncGroupId fg = request.GetFunctionGroupId();
        FuncGroupStateId fgs = request.GetFunctionGroupStateId();
        if (machineStateManager.CheckTransition(fg, fgs) == msm::SpecialAction::IGNORE_REQUEST)
        {
            nothing_special = false;
            // If at least one transition is to be ignored, then we ignore the whole bulk.
        }
    }

    if (nothing_special)
    {
        // Process all requests.
        for (auto& request : requestContainer)
        {
            request.ProcessRequest(funcGroupManager, notificationHelper, translator, processAccessor);
            static_cast<void>(notificationHelper);
        }
    }
}

void FuncGroupController::HandleStateRequests()
{
    PipcMessageSTM baseMessage;
    StdReturnType result = channel.ReadNextMessage(baseMessage);
    while (result == StdReturnType::OK)
    {
        switch (baseMessage.msgType)
        {
            case PipcMessageSTM::MessageType::SET_STATE:
                HandleSetStateMessage(baseMessage, channel);
                break;
            case PipcMessageSTM::MessageType::GET_STATE:
                HandleGetStateMessage(baseMessage, channel);
                break;
            case PipcMessageSTM::MessageType::GET_EXECUTION_ERROR:
                HandleGetExecutionErrorMessage(baseMessage, channel);
                break;
            default: // including SET_STATE_RESPONSE, GET_STATE_RESPONSE, GET_EXECUTION_ERROR_RESPONSE, INVALID
                log::Log(Severity::WARN, "FuncGroupController::HandleStateRequest() - Illegal message type.");
                break;
        }
        result = channel.ReadNextMessage(baseMessage);
        static_cast<void>(baseMessage);
    }
}

void FuncGroupController::HandleSetStateMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleSetStateMessage called.");

    const char* funcGroupNameptr = &request.funcGroupName[0];           // SCA fix for AUTOSAR.5.2.12M - pointer to array decay
    const char* funcGroupStateNameptr = &request.funcGroupStateName[0]; // SCA fix for AUTOSAR.5.2.12M - pointer to array decay
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    FuncGroupId group = translator.GetFuncGroupId(funcGroupNameptr);

    if (group != FuncGroupId::INVALID)
    {
        log::Log(Severity::CT_DEBUG, "FuncGroupController::HandleSetStateMessage() - FuncGroupData::GetFuncGroupId returned valid FG id");
        state = translator.GetFuncGroupStateId(group, funcGroupStateNameptr);
    }
    // As FGState remains invalid when group is invalid, this test is sufficient.
    if (FuncGroupStateId::INVALID == state)
    {
        log::Log(
                Severity::WARN,
                "FuncGroupController::HandleSetStateMessage() - set state message provides unknown function group (state) name");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                request.funcGroupName,
                request.funcGroupStateName);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }
    log::Log(Severity::CT_DEBUG, "FuncGroupData::GetFuncGroupStateId returned valid FG state id");

    pipc_sa::shmem::MappedPtr<const MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};

    if (machineFgDataMap.open() == pipc_sa::ReturnCode::kOk)
    {
        if ((FuncGroupStateId::OFF == state) && (0 == strncmp(funcGroupNameptr, machineFgDataMap->MachineFG, strlen(funcGroupNameptr))))
        {
            log::Log(
                    Severity::WARN,
                    "FuncGroupController::HandleSetStateMessage() - set state message provides unknown function group (state) name");
            // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
            PipcMessageSTM response(
                    request.transactionId,
                    PipcMessageSTM::MessageType::SET_STATE_RESPONSE,
                    ::bosch::vrte::exm::StateClientResult::INVALID_TRANSITION,
                    request.funcGroupName,
                    request.funcGroupStateName);
            // Ignore the return val of SendMessage, an error is reported inside of the function
            (void)channel.SendMessage(response);
            static_cast<void>(response);
            return;
        }
    }
    else
    {
        log::Log(Severity::ERROR, "FuncGroupController::HandleSetStateMessage() -Not able to open the MachineFGData");
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoStateManagement);
        return;
    }

    // Check if request already exists.
    FuncGroupRequest* fgRequest = nullptr;
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    result = requestContainer.GetRequest(group, &fgRequest);
    if (result == StdReturnType::OK)
    {
// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as IsWaitingForResult is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (fgRequest->IsWaitingForResult())
        {
            // Request exists, but is already in processing.
            // Therefore a new element is needed, cancellation is done by FGM.
            result = StdReturnType::GENERAL_ERROR;
        }

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on
    }
    if (result != StdReturnType::OK)
    {
        // Request not found. Try to allocate a new element.
        result = requestContainer.GetFreeElement(&fgRequest);
    }
// Check if we finally got a request.

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as GetFreeElement is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - no free container available for this 'set state message'");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES,
                request.funcGroupName,
                request.funcGroupStateName);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif

    result = fgRequest->SetRequest(group, state, static_cast<uint8_t>(request.transactionId), &channel, translator);

    // clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as state is implicitly checked and channel cannot be nullptr>
    #    pragma CTC SKIP
    #endif

    if (result != StdReturnType::OK)
    {
        // This code is unreachable, as state is implicitly checked and channel can't be
        // nullptr.
        log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - function group transition request failed");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::FAILED,
                request.funcGroupName,
                request.funcGroupStateName);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on
}

void FuncGroupController::HandleGetStateMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleGetStateMessage called.");

    // Translate identifier
    const char* funcGroupNameptr = &request.funcGroupName[0];
    FuncGroupId group = translator.GetFuncGroupId(funcGroupNameptr);
    if (FuncGroupId::INVALID == group)
    {
        log::Log(
                Severity::WARN,
                "FuncGroupController::HandleGetStateMessage() - invalid function group name provided by 'get state' message");
        const char* empty_string = "";
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::GET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                request.funcGroupName,
                empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    StdReturnType result{FuncGroupManager.GetState(group, &state)};
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetStateMessage() - failed to get the current function group state");
        const char* empty_string = "";
        PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::FAILED,
            request.funcGroupName,
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }
    // Got state. Translate state id to to string and send.
    ::bosch::vrte::exm::StateClientResult returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;

    switch (state)
    {
        case FuncGroupStateId::CANCELED:
        {
            // This line is unreachable, as CANCELLED is only reported for a set state and not
            // persistent.
            returnResult = ::bosch::vrte::exm::StateClientResult::CANCELLED;
            break;
        }
        case FuncGroupStateId::INVALID:
        {
            // Unreachable, INVALID is set on construction and overwritten on Init.
            returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;
            break;
        }
        case FuncGroupStateId::INTRANSITION:
        {
            returnResult = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
            break;
        }
        case FuncGroupStateId::ERROR:
        {
            // In principle, we could return OK as well and give "Error" as state, but that would
            // require a translation to this state.
            returnResult = ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE;
            break;
        }
        case FuncGroupStateId::OFF:
        default:
        {
            returnResult = ::bosch::vrte::exm::StateClientResult::OK;
            break;
        }
    }
    fga::FuncGroupStateArPath fgStateName;
    if (::bosch::vrte::exm::StateClientResult::OK == returnResult)
    {
        result = translator.GetFuncGroupState(group, state, fgStateName);
        if (result != StdReturnType::OK)
        {
            returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;
        }
    }
    PipcMessageSTM response(
        request.transactionId,
        PipcMessageSTM::MessageType::GET_STATE_RESPONSE,
        returnResult,
        request.funcGroupName,
        request.fgStateName);
#else

    ::bosch::vrte::exm::StateClientResult returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;
    StdReturnType result{funcGroupManager.GetMachineFGStartupErrorCause(group, returnResult)};
    if (result == StdReturnType::INVALID_STATE)
    {
        returnResult = ::bosch::vrte::exm::StateClientResult::IN_TRANSITION;
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetStateMessage() - failed to get MachineFG.Startup error cause.");
    }
    else
    {
        // do nothing
    }

    const char* empty_string = "";
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM response(
            request.transactionId, PipcMessageSTM::MessageType::GET_STATE_RESPONSE, returnResult, request.funcGroupName, empty_string);
#endif

    // Ignore the return val of SendMessage, an error is reported inside of the function
    (void)channel.SendMessage(response);
    static_cast<void>(response);
}

void FuncGroupController::HandleGetExecutionErrorMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleGetExecutionErrorMessage called.");
    const char* empty_string = "";

    // Translate identifier
    const char* funcGroupNameptr = &request.funcGroupName[0];
    FuncGroupId group = translator.GetFuncGroupId(funcGroupNameptr);
    if (FuncGroupId::INVALID == group)
    {
        log::Log(
                Severity::WARN,
                "FuncGroupController::HandleGetExecutionErrorMessage() - invalid function group name provided by 'get state' message");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                request.funcGroupName,
                empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }

    AppInstId processId = AppInstId::INVALID;
    StdReturnType result{funcGroupManager.GetExecutionError(group, processId)};
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - failed to get processId");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                request.funcGroupName,
                empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }

    utils::ApplicationInfo appInfo;
    result = processAccessor.GetAppInfo(processId, appInfo);

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - failed to get appinfo");
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response(
                request.transactionId,
                PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                request.funcGroupName,
                empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(response);
        static_cast<void>(response);
        return;
    }

    ara::core::pmr::polymorphic_allocator<char> alloc(exm::utils::DaemonMemoryPool::get().get_memory_resource());
    exm::utils::PmrString buf{ara::core::to_string(appInfo.executionError, alloc)};

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE,
            request.funcGroupName,
            buf.c_str());
    // Ignore the return val of SendMessage, an error is reported inside of the function
    (void)channel.SendMessage(response);
    static_cast<void>(response);
}

void FuncGroupController::Cancel()
{
    finishLoop.store(true);
    log::Log(Severity::CT_DEBUG, "FuncGroupController::Cancel successfully executed");
}

StdReturnType FuncGroupController::Join()
{
    if (isInitialized)
    {
        isInitialized = false;
        log::Log(Severity::CT_DEBUG, "FuncGroupController::Join successfully executed");
        return readThread.join();
    }
    else
    {
        // Be permissive, join is successful if there is nothing to do.
        log::Log(Severity::CT_DEBUG, "FuncGroupController::Join successfully executed");
        return StdReturnType::OK;
    }
}

FuncGroupController::NotificationHelper::NotificationHelper(rep::ICriticalError& errorReporter_)
        : IFuncGroupNotificator(), internClient(), internServer(), errorReporter(errorReporter_)
{
// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as create is an external functionality and cannot be forced to fail.Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    /* RULECHECKER_comment(2, 1, check_octal_constant, "The API takes an octal constant as a parameter", true); */
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    if (internServer.create("FGCInternal", 0600U) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "FGM::FuncGroup Failed to create PiPC server.");
    }
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    else
    {
        // do nothing
    }
}

FuncGroupController::NotificationHelper::~NotificationHelper()
{
    (void)internServer.close();
    (void)internClient.close();
}

void FuncGroupController::NotificationHelper::FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state)
{
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM message(static_cast<int16_t>(group), static_cast<int16_t>(state));

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT cannot cover else condition as trySend is an external functionality and cannot be forced to \
                                 fail.Uncovered route is reviewed to match the design>
#pragma CTC SKIP
#endif

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    if (internServer.trySend(message) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "FuncGroupController::NotificationHelper::FuncGroupStateChanged: Sending msg failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

    else
    {
        // do nothing
    }

    static_cast<void>(message);
}

void FuncGroupController::NotificationHelper::FuncGroupStateChanged(
        const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause)
{
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM message(static_cast<int16_t>(group), static_cast<int16_t>(state), cause);

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT cannot cover else condition as trySend is an external functionality and cannot be forced to \
                                 fail.Uncovered route is reviewed to match the design>
#pragma CTC SKIP
#endif

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    if (internServer.trySend(message) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(Severity::ERROR, "FuncGroupController::NotificationHelper::FuncGroupStateChanged: Sending msg failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

    else
    {
        // do nothing
    }

    static_cast<void>(message);
}

void FuncGroupController::NotificationHelper::ProcessNotifications(IFuncGroupNotificator& receiver)
{
    const char* server = "FGCInternal";

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT cannot cover else condition as connect is an external functionality and cannot be forced to \
                                 fail.Uncovered route is reviewed to match the design>
#pragma CTC SKIP
#endif

    if (internClient.connect(server, pipc_sa::pimp::ConnectionMode::kStraight) != pipc_sa::ReturnCode::kOk)
    {
        log::Log(
                Severity::ERROR,
                "FuncGroupController::NotificationHelper::ProcessNotifications: Failed to connect to the internal socket!");
        return;
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

    else
    {
        // do nothing
    }

    PipcMessageSTM* peek;

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION < UT cannot cover else condition as tryPeek is an external functionality and cannot be forced to \
                                 fail.Uncovered route is reviewed to match the design>
#pragma CTC SKIP
#endif

    while (internClient.tryPeek(peek) == pipc_sa::ReturnCode::kOk)
    {

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
        PipcMessageSTM response;
        pipc_sa::ReturnCode result =
                internClient.tryReceive(response); // Internal messages should not get lost, as they contain the transition error.

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as tryReceive is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (result != pipc_sa::ReturnCode::kOk)
        {
            // Any other error shall be reported.
            log::Log(
                    Severity::ERROR,
                    "FuncGroupController::NotificationHelper::ProcessNotifications: Error reading the notification message!");
            errorReporter.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
            return;
        }

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        else
        {
            auto id = static_cast<FuncGroupId>(response.funcGroupId);
            auto stateId = static_cast<FuncGroupStateId>(response.funcGroupStateId);

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as response.setResult cannot be forced to fail.Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (response.setResult != ::bosch::vrte::exm::StateClientResult::OK)
            {
                receiver.FuncGroupStateChanged(id, stateId, response.setResult);
            }

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
                receiver.FuncGroupStateChanged(id, stateId);
            }
        }
    }

    (void)peek;
}
} // namespace exm
