//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupController.cpp
/// @brief     Declaration/Definition of FuncGroupController
/// @author    baetz
//=============================================================================
#include "fgctrl/FuncGroupController.hpp"
#include "fgchnl/FuncGroupMessages.hpp"
#include "fgctrl/FuncGroupRequest.hpp"
#include "log/Debug.hpp"
#include "log/Logger.hpp"
#include "utils/SerializeAdapter.hpp"
#include "utils/Types.hpp"

#include "utils/c/errno.hpp"       //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp"      //wrapper to prevent direct inclusion of libc headers

#include <unistd.h>

namespace exm
{

FuncGroupController::FuncGroupController(
    IFuncGroup& funcGroupManager_,
    fga::IFuncGroupUniqueIdTranslator& translator_,
    msm::ISpecialStateTransitionCheck& itranscheck,
    rep::ICriticalError& errorReporter_,
    apl::IAppInstPropertiesAccessor& processAccessor_)
    : IFuncGroupNotificator()
    , utils::IThread()
    , notificatonHelper(errorReporter_)
    , funcGroupManager(funcGroupManager_)
    , translator(translator_)
    , errorReporter(errorReporter_)
    , machineStateManager(itranscheck)
    , channels()
    , readDescriptors()   //PRQA S 2427 # This is of structure type which is defined outside ExM.
    , nrOfUsedChannels(0U)
    , requestContainer()
    , readThread()
    , finishLoop(false)
    , isInitialized(false)
    , processAccessor(processAccessor_)
{
    // initialize the whole readDescriptors[] array
    for (uint32_t i = 0U; i < (fgctrl::config::maxNrOfSupportedChannels + 1U); i++)
    {
        readDescriptors[i].fd = -1;
        /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
        readDescriptors[i].events = POLLIN;
        readDescriptors[i].revents = 0;
    }
}

FuncGroupController::~FuncGroupController() {}

StdReturnType FuncGroupController::StartWaitingForRequests(
    FileDesc fdPairs[], uint32_t nrOfDescriptorPairs, const utils::Pipe& internalPipe)
{
    // Check inputs
    if ((nullptr == fdPairs) || (nrOfDescriptorPairs > fgctrl::config::maxNrOfSupportedChannels))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    // Init channels
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    nrOfUsedChannels = nrOfDescriptorPairs;
    for (uint32_t i = 0U; i < nrOfUsedChannels; i++)
    {
        result = channels[i].Init(fdPairs[i * 2U], fdPairs[(i * 2U) + 1U]);
        if (result != StdReturnType::OK)
        {
            return result;
        }
        readDescriptors[i].fd = fdPairs[i * 2U];
        // the other values of readDescriptors[i] are initilized in the constructor
    }
    result = notificatonHelper.Initialize(internalPipe);
    if (result != StdReturnType::OK)
    {
        return result;
    }
    // Configure the next descriptor for use with notifiactionHelper.
    readDescriptors[nrOfUsedChannels].fd = internalPipe.read_fd;
    // the other values of readDescriptors[i] are initilized in the constructor

    // Init thread, start thread
    const char* name = "EM_FgControl";
    result = readThread.create(*this, name);
    if (result != StdReturnType::OK)
    {
        return result;
    }
    isInitialized = true;
    return StdReturnType::OK;
}

FuncGroupRequest*  FuncGroupController::FuncGroupStateChangedInternal(const FuncGroupId& group)
{
    FuncGroupRequest* request = nullptr;
    StdReturnType result = requestContainer.GetRequest(group, &request);
    if ((result != StdReturnType::OK) || (nullptr == request))
    {
        log::Log(Severity::WARN,
            "FuncGroupController::FuncGroupStateChanged: Requested FG %d not found.",
            static_cast<int32_t>(group));
        return nullptr;
    }
    return request;
}

void FuncGroupController::FuncGroupStateChanged(
    const FuncGroupId& group, const FuncGroupStateId& state)
{
    FuncGroupRequest* request = FuncGroupStateChangedInternal(group);
    if (request != nullptr)
    {
        request->FuncGroupStateChanged(state, translator);
    }
}

void FuncGroupController::FuncGroupStateChanged(
    const FuncGroupId& group, const FuncGroupStateId& state, ::bosch::vrte::exm::StateClientResult& cause)
{
    FuncGroupRequest* request = FuncGroupStateChangedInternal(group);
    if (request != nullptr)
    {
        request->FuncGroupStateChanged(state, translator, cause);
    }
}

void FuncGroupController::routine()
{
    Integer pollRv = -1;
    while (!finishLoop)
    {
        // Poll will return immediately if any pipe still has messages pending.
        //+1 is for notification channel.
        pollRv = poll(readDescriptors, nrOfUsedChannels + 1U, static_cast<Integer>(fgctrl::config::pollLoopTimeMs));

        if (utils::IpcServer::pollError == pollRv)
        {
            if ((EINTR == errno) || (EAGAIN == errno))
            {
                // we have to restart polling
            }
            else
            {
                log::Log(Severity::ERROR,
                    "FuncGroupController::DoReceiveRequestsAndNotifications() - Posix Errno: %d",
                    errno);
                errorReporter.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                finishLoop = true;
            }
        }
        else if (utils::IpcServer::pollTimeout == pollRv)
        {
            // No messages pending (anymore). Retry.
        }
        else
        {
            // Some descriptors have data available. Handle all of them.
            HandlePendingRequests();

            bool nothing_special = true;
            for (auto& request : requestContainer)
            {
                FuncGroupId fg = request.GetFunctionGroupId();
                FuncGroupStateId fgs = request.GetFunctionGroupStateId();
                if (machineStateManager.CheckTransition(fg, fgs) == msm::SpecialAction::IGNORE_REQUEST)
                {
                    nothing_special = false;
                    // if at least one transition is to be ignored, then we ignore the whole bulk.
                }
            }

            if (nothing_special)
            {
                // Try to process all requests.
                for (auto& request: requestContainer)
                {
                    request.ProcessRequest(funcGroupManager, notificatonHelper, translator);
                    static_cast<void>(notificatonHelper);
                }
            }
        }
    }
}

void FuncGroupController::HandlePendingRequests()
{
    pollfd* currentDescriptor = nullptr;
    // Handle all incoming requests first.
    for (uint32_t i = 0U; i < nrOfUsedChannels; i++)
    {
        currentDescriptor = &readDescriptors[i];
        if (0 == currentDescriptor->revents)
        {
            // Nothing to do for that descriptor.
            continue;
        }
        /* RULECHECKER_comment(1, 1, check_bitop_type, "These are standard library macros and don't have a unsigned at the API level.", true); */
        if ((currentDescriptor->revents & (POLLERR | POLLHUP | POLLNVAL))   // PRQA S 3003 # This bitwise operation is
            != 0)                                                           // documented and prescribed by the Posix standard
        {
            // an error occurred reading the FD.
            log::Log(Severity::WARN,
                "FuncGroupController::HandlePendingRequests() - Error reading FD. poll revents "
                "flags: %d",
                currentDescriptor->revents);
        }
        else
        {
            HandleStateRequests(i);
        }
    }
    // Check notification descriptor
    currentDescriptor = &readDescriptors[nrOfUsedChannels];
    /* RULECHECKER_comment(5, 3, check_bitop_type, "This is standard library macros and don't have a unsigned at the API level.", true); */
    if (0 == currentDescriptor->revents)
    {
        // No notifications, continue
    }
    else if (
        (currentDescriptor->revents & (POLLERR | POLLHUP | POLLNVAL))    // PRQA S 3003 # This bitwise operation
        != 0)                                                                                   // is documented and prescribed by the Posix standard
    {
        // Some error occurred reading the FD.
        log::Log(Severity::WARN,
            "FuncGroupController::HandlePendingRequests() - Error reading notification FD. poll "
            "revents flags: %d",
            readDescriptors[nrOfUsedChannels].revents);
    }
    else
    {
        // Notifications available
        notificatonHelper.ProcessNotifications(*this);
    }
}

void FuncGroupController::HandleStateRequests(uint32_t channelNr)
{
    FuncGroupMessage baseMessage;
    StdReturnType result = channels[channelNr].ReadNextMessage(&baseMessage);
    while (result == StdReturnType::OK)
    {
        switch (baseMessage.GetMessageType())
        {
            case FuncGroupMessage::MessageType::SET_STATE:
                HandleSetStateMessage(baseMessage, channels[channelNr]);
                break;
            case FuncGroupMessage::MessageType::GET_STATE:
                HandleGetStateMessage(baseMessage, channels[channelNr]);
                break;
            case FuncGroupMessage::MessageType::GET_EXECUTION_ERROR:
                HandleGetExecutionErrorMessage(baseMessage, channels[channelNr]);
                break;
            case FuncGroupMessage::MessageType::SET_STATE_RESPONSE:
            case FuncGroupMessage::MessageType::GET_STATE_RESPONSE:
            case FuncGroupMessage::MessageType::GET_EXECUTION_ERROR_RESPONSE:
            case FuncGroupMessage::MessageType::INVALID:
                log::Log(Severity::WARN, "FuncGroupController::HandleStateRequest() - Illegal message type.");
                break;
        }
        result = channels[channelNr].ReadNextMessage(&baseMessage);
        static_cast<void>(baseMessage);
    }
}

void FuncGroupController::HandleSetStateMessage(const FuncGroupMessage& baseMsg, Channel& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleSetStateMessage called.");
    // Parse data, check result
    SetStateRequestMsg request(baseMsg);
    StdReturnType result = request.ParsePayload();
    if ((result != StdReturnType::OK) || (0U == request.content.size()))
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - failed to parse set state message");
        const char* empty_string = "";
        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::SET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE,
            empty_string,
            empty_string);
        // Ignore the return value of SendMessage, errors are reported inside it
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }
    for (const auto& oneRequest : request.content)
    {
        // Translate identifiers
        FuncGroupStateId state = FuncGroupStateId::INVALID;
        FuncGroupId group = translator.GetFuncGroupId(oneRequest.funcGroup.getString());

        if (group != FuncGroupId::INVALID)
        {
            state = translator.GetFuncGroupStateId(group, oneRequest.funcGroupState.getString());
        }
        // As FGState remains invalid when group is invalid, this test is sufficient.
        if (FuncGroupStateId::INVALID == state)
        {
            log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - set state message provides unknown function group (state) name");
            StateResponseMsg response(
                request.getTransactionId(),
                StateResponseMsg::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
                oneRequest.funcGroup.getString(),
                oneRequest.funcGroupState.getString());
            // Ignore the return val of SendMessage, an error is reported inside of the function
            (void)channel.SendMessage(&response);
            static_cast<void>(response);
            continue;
        }

        if ((FuncGroupStateId::OFF == state) && (0 == strcmp(oneRequest.funcGroup.getString(), FuncGroup::MachineFG)))
        {
            log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - set state message provides unknown function group (state) name");
            StateResponseMsg response(
                request.getTransactionId(),
                StateResponseMsg::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INVALID_TRANSITION,
                oneRequest.funcGroup.getString(),
                oneRequest.funcGroupState.getString());
            // Ignore the return val of SendMessage, an error is reported inside of the function
            (void)channel.SendMessage(&response);
            static_cast<void>(response);
            break;
        }

        // Check if request already exists.
        FuncGroupRequest* fgRequest = nullptr;
        result = requestContainer.GetRequest(group, &fgRequest);
        if (result == StdReturnType::OK)
        {
            if (fgRequest->IsWaitingForResult())
            {
                // Request exists, but is already in processing.
                // Therefore a new element is needed, cancellation is done by FGM.
                result = StdReturnType::GENERAL_ERROR;
            }
        }
        if (result != StdReturnType::OK)
        {
            // Request not found. Try to allocate a new element.
            result = requestContainer.GetFreeElement(&fgRequest);
        }
        // Check if we finally got a request.
        if (result != StdReturnType::OK)
        {
            log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - no free container available for this 'set state message'");
            StateResponseMsg response(
                request.getTransactionId(),
                StateResponseMsg::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES,
                oneRequest.funcGroup.getString(),
                oneRequest.funcGroupState.getString());
            // Ignore the return val of SendMessage, an error is reported inside of the function
            (void)channel.SendMessage(&response);
            static_cast<void>(response);
            continue;
        }
        result
            = fgRequest->SetRequest(group, state, request.getTransactionId(), &channel, translator);
        if (result != StdReturnType::OK)
        {
            // This code is unreachable, as state is implicitly checked and channel can't be
            // nullptr.
            log::Log(Severity::WARN, "FuncGroupController::HandleSetStateMessage() - function group transition request failed");
            StateResponseMsg response(
                request.getTransactionId(),
                StateResponseMsg::MessageType::SET_STATE_RESPONSE,
                ::bosch::vrte::exm::StateClientResult::FAILED,
                oneRequest.funcGroup.getString(),
                oneRequest.funcGroupState.getString());
            // Ignore the return val of SendMessage, an error is reported inside of the function
            (void)channel.SendMessage(&response);
            static_cast<void>(response);
        }
    }
}

void FuncGroupController::HandleGetStateMessage(const FuncGroupMessage& baseMsg, Channel& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleGetStateMessage called.");
    // Parse data, check result
    GetStateRequestMsg request(baseMsg);
    StdReturnType result = request.ParsePayload();
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetStateMessage() - failed to parse 'get state' message");
        const char* empty_string = "";
        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE,
            empty_string,
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }
    // Translate identifier
    FuncGroupId group = translator.GetFuncGroupId(request.funcGroup.getString());
    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetStateMessage() - invalid function group name provided by 'get state' message");
        const char* empty_string = "";
        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            request.funcGroup.getString(),
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 
    FuncGroupStateId state = FuncGroupStateId::INVALID;
    result = funcGroupManager.GetState(group, &state);
    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetStateMessage() - failed to get the current function group state");
        const char* empty_string = "";
        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::FAILED,
            request.funcGroup.getString(),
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
    fga::FuncGroupStateName fgStateName;
    if (::bosch::vrte::exm::StateClientResult::OK == returnResult)
    {
        result = translator.GetFuncGroupState(group, state, fgStateName);
        if (result != StdReturnType::OK)
        {
            returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;
        }
    }
    StateResponseMsg response(
        request.getTransactionId(),
        StateResponseMsg::MessageType::GET_STATE_RESPONSE,
        returnResult,
        request.funcGroup.getString(),
        fgStateName.AsStr());
#else

    ::bosch::vrte::exm::StateClientResult returnResult = ::bosch::vrte::exm::StateClientResult::FAILED;
    result = funcGroupManager.GetMachineFGStartupErrorCause(group, returnResult);
    if ( result == StdReturnType::INVALID_STATE)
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
    StateResponseMsg response(
        request.getTransactionId(),
        StateResponseMsg::MessageType::GET_STATE_RESPONSE,
        returnResult,
        request.funcGroup.getString(),
        empty_string);
#endif

    // Ignore the return val of SendMessage, an error is reported inside of the function
    (void)channel.SendMessage(&response);
    static_cast<void>(response);
}

void FuncGroupController::HandleGetExecutionErrorMessage(const FuncGroupMessage& baseMsg, Channel& channel)
{
    log::Log(Severity::DEBUG, "FuncGroupController::HandleGetExecutionErrorMessage called.");
    // Parse data, check result
    GetExecutionErrorRequestMsg request(baseMsg);
    StdReturnType result = request.ParsePayload();
    const char* empty_string = "";

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - failed to parse 'get state' message");

        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE,
            empty_string,
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }
    // Translate identifier
    FuncGroupId group = translator.GetFuncGroupId(request.funcGroup.getString());
    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - invalid function group name provided by 'get state' message");

        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            request.funcGroup.getString(),
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }

    AppInstId processId = AppInstId::INVALID;
    result = funcGroupManager.GetExecutionError(group, processId);
    if(result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - failed to get processId");

        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            request.funcGroup.getString(),
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }

    utils::ApplicationInfo appInfo;
    result = processAccessor.GetAppInfo(processId, appInfo);

    if(result != StdReturnType::OK)
    {
        log::Log(Severity::WARN, "FuncGroupController::HandleGetExecutionErrorMessage() - failed to get appinfo");

        StateResponseMsg response(
            request.getTransactionId(),
            StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            request.funcGroup.getString(),
            empty_string);
        // Ignore the return val of SendMessage, an error is reported inside of the function
        (void)channel.SendMessage(&response);
        static_cast<void>(response);
        return;
    }

    char buf[10];
    static_cast<void>(sprintf(buf, "%u", appInfo.executionError));
    StateResponseMsg response(
        request.getTransactionId(),
        StateResponseMsg::MessageType::GET_EXECUTION_ERROR_RESPONSE,
        ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE,
        request.funcGroup.getString(),
        buf);
    // Ignore the return val of SendMessage, an error is reported inside of the function
    (void)channel.SendMessage(&response);
    static_cast<void>(response);
}

void FuncGroupController::Cancel()
{
    finishLoop = true;
}

StdReturnType FuncGroupController::Join()
{
    if (isInitialized)
    {
        return readThread.join();
    }
    else
    {
        // Be permissive, join is successful if there is nothing to do.
        return StdReturnType::OK;
    }
}

FuncGroupController::NotificationHelper::NotificationHelper(rep::ICriticalError& errorReporter_)
    : IFuncGroupNotificator(), sendToSelf(), errorReporter(errorReporter_)
{
}

FuncGroupController::NotificationHelper::~NotificationHelper() {}

void FuncGroupController::NotificationHelper::FuncGroupStateChanged(
    const FuncGroupId& group, const FuncGroupStateId& state)
{
    StateChangedMsg message(group, state);
    StdReturnType result = sendToSelf.SendMessage(&message);
    if (result != StdReturnType::OK)
    {
        // Internal messages should not get lost.
        log::Log(Severity::ERROR,
            "FuncGroupController::NotificationHelper::FuncGroupStateChanged: Sending msg failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    }
    static_cast<void>(message);
}

void FuncGroupController::NotificationHelper::FuncGroupStateChanged(
    const FuncGroupId &group,
    const FuncGroupStateId &state,
    ::bosch::vrte::exm::StateClientResult& cause){

    StateChangedMsg message(group, state, cause);
    StdReturnType result = sendToSelf.SendMessage(&message);
    if (result != StdReturnType::OK)
    {
        // Internal messages should not get lost.
        log::Log(Severity::ERROR,
            "FuncGroupController::NotificationHelper::FuncGroupStateChanged: Sending msg failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
    }
    static_cast<void>(message);
}


StdReturnType FuncGroupController::NotificationHelper::Initialize(const utils::Pipe& internalPipe)
{
    return sendToSelf.Init(internalPipe.read_fd, internalPipe.write_fd);
}

void FuncGroupController::NotificationHelper::ProcessNotifications(IFuncGroupNotificator& receiver)
{
    StateChangedMsg response;
    StdReturnType result = sendToSelf.ReadNextMessage(&response);
    if (result != StdReturnType::OK)
    {
        // Internal messages should not get lost.
        log::Log(Severity::ERROR,
            "FuncGroupController::NotificationHelper::ProcessNotifications: Reading msg failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return;
    }
    // No need to call ParsePayload, message has no payload.

    // NOTE(Sarmis) if we don't have a specific error specified,
    // simply use the old workflow
    if(response.cause != ::bosch::vrte::exm::StateClientResult::OK){
        receiver.FuncGroupStateChanged(response.group, response.state, response.cause);
    } else {
        receiver.FuncGroupStateChanged(response.group, response.state);
    }
}

FuncGroupController::StateChangedMsg::StateChangedMsg(FuncGroupId fg, FuncGroupStateId fgState)
    : IChannelMessage(), group(fg), state(fgState), cause(::bosch::vrte::exm::StateClientResult::OK), msgBuffer()
{
    // Assertion to ensure internal pipe does not loose messages.
    static_assert(
        fgctrl::config::maxNrOfRequests * messageSize < PIPE_BUF,
        "FuncGroupController: Too many possible requests in parallel, messages may get lost.");
}

FuncGroupController::StateChangedMsg::StateChangedMsg(FuncGroupId fg, FuncGroupStateId fgState, ::bosch::vrte::exm::StateClientResult resultCause)
    : IChannelMessage(), group(fg), state(fgState), cause(resultCause), msgBuffer()
{
    // Assertion to ensure internal pipe does not loose messages.
    static_assert(
        fgctrl::config::maxNrOfRequests * messageSize < PIPE_BUF,
        "FuncGroupController: Too many possible requests in parallel, messages may get lost.");
}

FuncGroupController::StateChangedMsg::StateChangedMsg()
    : IChannelMessage(), group(FuncGroupId::INVALID), state(FuncGroupStateId::INVALID), msgBuffer()
{
}

FuncGroupController::StateChangedMsg::~StateChangedMsg()
{
    // intentionally empty
}

uint8_t* FuncGroupController::StateChangedMsg::GetHeaderBuffer() { return msgBuffer; }

uint32_t FuncGroupController::StateChangedMsg::GetHeaderSize() const
{
    // Message is header only.
    return messageSize;
}

StdReturnType FuncGroupController::StateChangedMsg::ParseHeader()
{
    if (messageId != msgBuffer[0])
    {
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t offset = sizeof(messageId);

    TRY(utils::SerializeAdapter::DeSerialize(&group, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for DeSerialize
                                                                                           //    because we de-serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::DeSerialize(&state, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for DeSerialize
                                                                                                 //    because we de-serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::DeSerialize(&cause, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for DeSerialize
                                                                                                 //    because we de-serialize on integral/enum types, which cannot fail.
    static_cast<void>(group);
    static_cast<void>(state);
    static_cast<void>(cause);
    static_cast<void>(offset);
    return StdReturnType::OK;
}

uint8_t* FuncGroupController::StateChangedMsg::GetPayloadBuffer()
{
    return &msgBuffer[GetHeaderSize()];
}

uint32_t FuncGroupController::StateChangedMsg::GetPayloadSize() const { return 0U; }

StdReturnType FuncGroupController::StateChangedMsg::ParsePayload() { return StdReturnType::OK; }

StdReturnType FuncGroupController::StateChangedMsg::PrepareMessage()
{
    msgBuffer[0] = messageId;
    uint32_t offset = sizeof(messageId);

    TRY(utils::SerializeAdapter::Serialize(group, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for Serialize
                                                                                            //  because we serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::Serialize(state, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for Serialize
                                                                                             //  because we serialize on integral/enum types, which cannot fail.
    TRY(utils::SerializeAdapter::Serialize(cause, msgBuffer, &offset, sizeof(msgBuffer))); //Not covered : Not possible to achieve negative test condition for Serialize
    static_cast<void>(*msgBuffer);                                                             //  because we serialize on integral/enum types, which cannot fail.
    static_cast<void>(offset);
    return StdReturnType::OK;
}

const uint8_t* FuncGroupController::StateChangedMsg::GetMessage() const { return msgBuffer; }

uint32_t FuncGroupController::StateChangedMsg::GetMessageSize() const { return messageSize; }

/*This method is defined to avoid undefined extern SCA warning */
void* FuncGroupController::StartReadThread(void* argument)
{
    argument = nullptr;
    return argument;

};

} // namespace exm
