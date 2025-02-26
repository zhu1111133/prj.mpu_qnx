//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupJob.cpp
/// @brief     Definition of FuncGroupJob
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#include "fgclt/FuncGroupJob.hpp"
#include "fgchnl/GetStateRequestMsg.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "utils/Array.hpp"
#include "utils/Try.hpp"
#include "utils/MutexGuard.hpp"

namespace exm
{

FuncGroupJob::~FuncGroupJob()
{
    // intentionally empty
}

FuncGroupJob::FuncGroupJob()
    : utils::ITimeoutNotificator(), jobState(JobState::NOT_INITIALIZED), transactionId(0U), getStateResponseBuffer(nullptr), getStateResponseMaxSize(0U), ipcTimeout(nullptr), caller(nullptr), stateMutex(), pendingResponses(0U), failedTransitions(0U), channel(nullptr), getStateTimeoutTime(), nextTimeNotifyIsForResend(false), funcGroupBuffer()
{
    (void)memset(funcGroupBuffer, 0, sizeof(funcGroupBuffer)); //PRQA S 4127 # only initializing buffer in ctor body
}

void FuncGroupJob::Cancel()
{
    LOCK(stateMutex, "FuncGroupJob::Cancel: Mutex acquisition failed.", );
    (void)ipcTimeout->Cancel();
    jobState = JobState::IDLE;
}

StdReturnType FuncGroupJob::CheckFinishGetState(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
{
    StackDataGetStateFinished stackObjGetState;
    StdReturnType res = StdReturnType::GENERAL_ERROR;
    {
        LOCK(stateMutex, "FuncGroupJob::CheckFinishGetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
        res = InsideCheckFinishGetState(transactionId_, result, funcGroup, funcGroupState, stackObjGetState);
    }
    stackObjGetState.CheckCallGetStateFinished();
    return res;
}

void FuncGroupJob::FinishGetState(::bosch::vrte::exm::StateClientResult result, const char* funcGroupState, StackDataGetStateFinished& stackObjGetState)
{
    //Beyond this point nullptr checks for caller and timeout objects are not necessary,
    //as state can only be reached if references are set.
    uint32_t maxStringLength = static_cast<uint32_t>(strnlen(funcGroupState, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME));

    // Use getStateResponseBuffer as an array reference to enable indexing without MISRA warnings
    auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getStateResponseBuffer);

    //+1 is to add a trailing \0, even though we also pass size.
    if ((maxStringLength + 1U) > getStateResponseMaxSize)
    {
        log::Log(Severity::WARN, "FuncGroupJob::FinishGetState: Response too long (or buffer too small). Will be truncated.");
        maxStringLength = getStateResponseMaxSize;
        if (getStateResponseMaxSize > 0U)
        {
            maxStringLength -= 1U;
        }
    }
    (void)memcpy(stateResponseBuffer, funcGroupState, maxStringLength);
    stateResponseBuffer[maxStringLength] = '\0';
    // We should continue even if the timeout cancellation fails
    (void)ipcTimeout->Cancel();
    //The job is reset to IDLE state a little later than the callback,
    //so there is a short gap in which notification was called, but job is not available yet.
    stackObjGetState.StoreData(result, stateResponseBuffer, maxStringLength, caller);
    jobState = JobState::IDLE;
}

void FuncGroupJob::FinishGetExecutionError(::bosch::vrte::exm::StateClientResult result, const char* process, StackDataGetExecutionErrorFinished & stackObjGetExecutionError)
{
    //Beyond this point nullptr checks for caller and timeout objects are not necessary,
    //as state can only be reached if references are set.
    uint32_t maxStringLength = static_cast<uint32_t>(strnlen(process, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME));

    // Use getExecutionErrorResponseBuffer as an array reference to enable indexing without MISRA warnings
    auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getExecutionErrorResponseBuffer);

    //+1 is to add a trailing \0, even though we also pass size.
    if ((maxStringLength + 1U) > getStateResponseMaxSize)
    {
        log::Log(Severity::WARN, "FuncGroupJob::FinishGetExecutionError: Response too long (or buffer too small). Will be truncated.");
        maxStringLength = getExecutionErrorResponseMaxSize;
        if (getExecutionErrorResponseMaxSize > 0U)
        {
            maxStringLength -= 1U;
        }
    }
    // If the original buffer passed in to PrepareGetExecutionError was a const char* (for example
    // a literal string), then when it was stored in the member variable getExecutionErrorResponseBuffer
    // the "constness" is forgotten/discarded.
    // Unless the PrepareGetExecutionError function is modified to trap this problem (for example by
    // overloading with a version that takes a const char* and trapping it), then the following
    // code will cause a segmentation violation.
    // The only short-term practical course of action is to only write to the buffer if the max
    // length was non-zero (and hope the caller didn't pass in a const char*).
    if (getExecutionErrorResponseMaxSize > 0U)
    {
        (void)memcpy(stateResponseBuffer, process, maxStringLength);
        stateResponseBuffer[maxStringLength] = '\0';
    }

    // We should continue even if the timeout cancellation fails
    (void)ipcTimeout->Cancel();
    //The job is reset to IDLE state a little later than the callback,
    //so there is a short gap in which notification was called, but job is not available yet.
    stackObjGetExecutionError.StoreData(result, stateResponseBuffer, maxStringLength, caller);
    jobState = JobState::IDLE;
}

StdReturnType FuncGroupJob::CheckFinishGetExecutionError(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* process)
{
    StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    StdReturnType res = StdReturnType::GENERAL_ERROR;
    {
        LOCK(stateMutex, "FuncGroupJob::CheckFinishGetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
        res = InsideCheckFinishGetExecutionError(transactionId_, result, funcGroup, process, stackObjGetExecutionError);
    }

    // If this check is not here, then in the case of something going wrong with the
    // setup of this class, the function has a segmentation violation because some
    // (specifically the _caller) member variable(s) have not been initialised.
    // This class needs analysing to bring consistent naming conventions (sometimes
    // member variables are called XXXX_, sometimes XXXX, sometimes function parameters
    // are called XXXX_, sometimes XXXX etc) and also making sure it does not have a
    // segmentation violation if the caller calls the initialisation (and/or other public
    // member) functions in the "wrong" order.
    if (StdReturnType::OK == res)
    {
        stackObjGetExecutionError.CheckCallGetExecutionErrorFinished();
    }
    return res;
}

StdReturnType FuncGroupJob::CheckFinishSetState(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
{
    StackDataSetStateFinished stackObjSetState;
    StackDataSetStatePartFinished stackObjSetStatePart;
    StdReturnType res = StdReturnType::GENERAL_ERROR;
    {
        LOCK(stateMutex, "FuncGroupJob::CheckFinishSetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
        res = InsideCheckFinishSetState(transactionId_, result, funcGroup, funcGroupState, stackObjSetState, stackObjSetStatePart);
    }
    stackObjSetStatePart.CheckCallSetStatePartFinished();
    stackObjSetState.CheckCallSetStateFinished();

    return res;
}

void FuncGroupJob::ResendGetStateMessage(uint8_t receivedTransactionId, StackDataGetStateFinished& stackObjGetState)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;

    GetStateRequestMsg getStateMsg(receivedTransactionId, funcGroupBuffer);
    result = channel->SendMessage(&getStateMsg);
    static_cast<void>(getStateMsg);

    if (result == StdReturnType::OK)
    {
        DEBUG_INFO("FuncGroupJob::TimeoutNotification: Resending GetState successful.");
        jobState = JobState::WAIT_FOR_GET_STATE_BLOCKING;
        // Continue even if the timeout hasn't started successfully, we have already sent the message
        (void)ipcTimeout->Start(fgclt::config::defaultGetStateTimeoutMs, *this, nullptr);
    }
    else
    {
        //Abort

        // Use getStateResponseBuffer as an array reference to enable indexing without MISRA warnings
        auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getStateResponseBuffer);
        stateResponseBuffer[0] = '\0';
        stackObjGetState.StoreData(::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR, getStateResponseBuffer, 0U, caller);
        jobState = JobState::IDLE;
    }
}

StdReturnType FuncGroupJob::InsideCheckFinishGetState(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState, StackDataGetStateFinished& stackObjGetState)
{
    if (transactionId != transactionId_)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (!((JobState::WAIT_FOR_GET_STATE == jobState) || (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState)))
    {
        return StdReturnType::INVALID_STATE;
    }

    if (!((::bosch::vrte::exm::StateClientResult::IN_TRANSITION == result) && (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState)))
    {
        FinishGetState(result, funcGroupState, stackObjGetState);
    }
    else
    {
        //Retry getting GetState message.
        utils::Time temp;
        if(temp.Now() != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "FuncGroupJob::CheckFinishGetState: Fatal error in getting time.");
            FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
            return StdReturnType::OK;
        }
        DEBUG_INFO_F("FuncGroupJob::CheckFinishGetState: Now is %ld.", temp.getMs());
        if (!getStateTimeoutTime.GreaterOrEqualThan(temp))
        {
            //Time is up, no retry
            FinishGetState(::bosch::vrte::exm::StateClientResult::TIMEOUT, funcGroupState, stackObjGetState);
        }
        else
        {
            DEBUG_INFO("FuncGroupJob::CheckFinishGetState: Repeating getState due to blocking request.");
            //Time is not up yet, so try again.
            StdReturnType localResult = ipcTimeout->Cancel();
            //Ignore normal failures, may happen due to race with timeout.
            if (StdReturnType::FATAL_ERROR == localResult)
            {
                log::Log(Severity::ERROR, "FuncGroupJob::CheckFinishGetState: Fatal error in timeout cancellation.");
                FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
                return StdReturnType::OK;
            }
            //Remember function group for resending
            size_t length = strnlen(funcGroup, sizeof(funcGroupBuffer));
            (void)memcpy(funcGroupBuffer, funcGroup, length); //PRQA S 4127 # Can be ignored as only updating buffer by copy operation.
            nextTimeNotifyIsForResend = true;
            localResult = ipcTimeout->Start(fgclt::config::waitTimeBetweenBlockingGetStatesMs, *this, nullptr);
            if (localResult != StdReturnType::OK)
            {
                //Abort
                FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
            }
            else
            {
                if (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState)
                {
                    jobState = JobState::WAIT_FOR_RESEND;
                }
                //No statements beyond this point!
            }
        }
        static_cast<void>(temp);
    }
    return StdReturnType::OK;
}

StdReturnType FuncGroupJob::InsideCheckFinishSetState(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState, StackDataSetStateFinished& stackObjSetState, StackDataSetStatePartFinished& stackObjSetStatePart)
{
    if (transactionId != transactionId_)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // If current state is not WAITING_FOR_RESPONSE, the call is not valid and should be ignored
    if (JobState::WAIT_FOR_SET_STATE != jobState)
    {
        log::Log(Severity::WARN, "FuncGroupJob::CheckFinishSetState: Not in WAIT_FOR_SET_STATE state");
        return StdReturnType::INVALID_STATE;
    }
    if (0U == pendingResponses) {
        log::Log(Severity::WARN, "FuncGroupJob::CheckFinishSetState: No more responses expected.");
        return StdReturnType::OK;
    }

    //Beyond this point nullptr checks for caller and timeout objects are not necessary,
    //as state can only be reached if references are set.
    if (result != ::bosch::vrte::exm::StateClientResult::OK)
    {
        failedTransitions++;
    }
    stackObjSetStatePart.StoreData(result, funcGroup, funcGroupState, caller);

    //Check for 0 is already done above.
    pendingResponses--;
    if (0U == pendingResponses)
    {
        // Continue even if the timeout cancellation failed, we still need to report back
        (void)ipcTimeout->Cancel();
        /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
        ::bosch::vrte::exm::StateClientResult overallResult = (0U == failedTransitions ? ::bosch::vrte::exm::StateClientResult::OK : ::bosch::vrte::exm::StateClientResult::FAILED);
        stackObjSetState.StoreData(overallResult, failedTransitions, caller);

        jobState = JobState::IDLE;
    }
    return StdReturnType::OK;
}

StdReturnType FuncGroupJob::InsideCheckFinishGetExecutionError(uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* process, StackDataGetExecutionErrorFinished& stackObjGetExecutionError)
{
    if (transactionId != transactionId_)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (JobState::WAIT_FOR_GET_EXECUTION_ERROR != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }

    // The previous instance of code (which has existed for 2 years and is presumed to be functioning
    // correctly) checked whether the state was IN_TRANSITION, but this logic test was flawed
    // and always returned true. Consequently, FinishGetExecutionError was called regardless
    // (so there is no point checking).
    // This comment has been left in so if anyone in the future is looking at this code and
    // wondering if the next statement should be conditional on something, they will have a "heads-up".
    FinishGetExecutionError(result, process, stackObjGetExecutionError);

    (void) funcGroup;
    return StdReturnType::OK;
}

StdReturnType FuncGroupJob::InitJob(utils::ITimeoutServer& timeoutServer, IChannel& channel_)
{
    LOCK(stateMutex, "FuncGroupJob::InitJob: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
    if (JobState::NOT_INITIALIZED != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }

    channel = &channel_;
    StdReturnType result = timeoutServer.GetNew(&ipcTimeout);

    if (StdReturnType::OK == result)
    {
        jobState = JobState::IDLE;
    }
    return result;
}

StdReturnType FuncGroupJob::PrepareSetState(uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, uint32_t nrOfTransitionRequests)
{
    LOCK(stateMutex, "FuncGroupJob::PrepareSetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
    if (JobState::IDLE != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }
    transactionId = transactionId_;
    caller = &caller_;
    pendingResponses = nrOfTransitionRequests;
    failedTransitions = 0U;
    StdReturnType result = ipcTimeout->Start(fgclt::config::defaultRequestStateTimeoutMs, *this, ipcTimeout);
    if (result != StdReturnType::OK)
    {
        return result;
    }
    jobState = JobState::WAIT_FOR_SET_STATE;
    return StdReturnType::OK;
}

StdReturnType FuncGroupJob::PrepareGetState(uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, char* responseBuffer, uint32_t responseBufferSize, bool isBlocking, uint32_t timeoutMs)
{
    LOCK(stateMutex, "FuncGroupJob::PrepareGetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
    if (JobState::IDLE != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }

    transactionId = transactionId_;
    caller = &caller_;
    getStateResponseBuffer = responseBuffer;
    getStateResponseMaxSize = responseBufferSize;
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    if (isBlocking)
    {
        DEBUG_INFO_F("FuncGroupJob::PrepareGetState: Blocking job with %d ms.", timeoutMs);
        TRY(getStateTimeoutTime.Now());
        DEBUG_INFO_F("FuncGroupJob::PrepareGetState: Now is %ld.", getStateTimeoutTime.getMs());
        TRY(getStateTimeoutTime.Accumulate(timeoutMs));
        DEBUG_INFO_F("FuncGroupJob::PrepareGetState: Ends at %ld.", getStateTimeoutTime.getMs());
    }
    //Use timeout to check IPC timeout here.
    result = ipcTimeout->Start(fgclt::config::defaultGetStateTimeoutMs, *this, nullptr);

    if (result != StdReturnType::OK)
    {
        return result;
    }

    if (isBlocking)
    {
        jobState = JobState::WAIT_FOR_GET_STATE_BLOCKING;
    }
    else
    {
        jobState = JobState::WAIT_FOR_GET_STATE;
    }
    return result;
}

StdReturnType FuncGroupJob::PrepareGetExecutionError(uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, char* responseBuffer, uint32_t responseBufferSize)
{
    LOCK(stateMutex, "FuncGroupJob::PrepareGetExecutionError: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
    if (JobState::IDLE != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }

    transactionId = transactionId_;
    caller = &caller_;
    getExecutionErrorResponseBuffer = responseBuffer;
    getExecutionErrorResponseMaxSize = responseBufferSize;
    StdReturnType result = StdReturnType::GENERAL_ERROR;

    //Use timeout to check IPC timeout here.
    result = ipcTimeout->Start(fgclt::config::defaultGetExecutionErrorTimeoutMs, *this, nullptr);
    if (result == StdReturnType::OK)
    {
        jobState = JobState::WAIT_FOR_GET_EXECUTION_ERROR;
    }

    return result;
}

void FuncGroupJob::TimeoutNotification(void* userData)
{
    StackDataSetStateFinished stackObjSetState;
    StackDataGetStateFinished stackObjGetState;
    {
        LOCK(stateMutex, "FuncGroupJob::TimeoutNotification: Mutex acquisition failed.", );
        if (!((JobState::WAIT_FOR_SET_STATE == jobState) || (JobState::WAIT_FOR_GET_STATE == jobState) || (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState) || (JobState::WAIT_FOR_RESEND == jobState)))
        {
            return; // StdReturnType::INVALID_STATE;
        }
        //WA to remove compiler warning for unused param
        (void)userData;
        //Check state first.

        //Handle resending of get state message, if necessary.
        if (JobState::WAIT_FOR_RESEND == jobState)
        {
            ResendGetStateMessage(transactionId, stackObjGetState);
        }
        else
        {
            //Handle normal timeout
            DEBUG_INFO("FuncGroupJob::TimeoutNotification: Timeout.");

            ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::TIMEOUT;
            switch (jobState)
            {
            case JobState::WAIT_FOR_GET_STATE_BLOCKING:
            case JobState::WAIT_FOR_GET_STATE:
                stackObjGetState.StoreData(result, getStateResponseBuffer, getStateResponseMaxSize, caller);
                break;
            case JobState::WAIT_FOR_SET_STATE:
                stackObjSetState.StoreData(result, failedTransitions + pendingResponses, caller);
                break;
            case JobState::WAIT_FOR_RESEND:
            case JobState::IDLE:
            case JobState::NOT_INITIALIZED:
            default:
                log::Log(Severity::WARN, "FuncGroupJob::TimeoutNotification: Invalid job type.");
                break;
            }
            jobState = JobState::IDLE;
        }
    }
    stackObjGetState.CheckCallGetStateFinished();
    stackObjSetState.CheckCallSetStateFinished();
}

void FuncGroupJob::StackDataSetStateFinished::CheckCallSetStateFinished()
{
    if (doCall)
    {
        caller_->SetStateFinished(result_, nrOfFailedTransitions_);
    }
}

void FuncGroupJob::StackDataSetStateFinished::StoreData(::bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions, ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    doCall = true;
    caller_ = caller;
    result_ = result;
    nrOfFailedTransitions_ = nrOfFailedTransitions;
}

void FuncGroupJob::StackDataSetStatePartFinished::CheckCallSetStatePartFinished()
{
    if (doCall)
    {
        caller_->SetStatePartFinished(result_, funcGroup_, funcGroupState_);
    }
}

void FuncGroupJob::StackDataSetStatePartFinished::StoreData(::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState, ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    doCall = true;
    caller_ = caller;
    result_ = result;
    funcGroup_ = funcGroup;
    funcGroupState_ = funcGroupState;
}

void FuncGroupJob::StackDataGetStateFinished::CheckCallGetStateFinished()
{
    if (doCall)
    {
        caller_->GetStateFinished(result_, getStateResponseBuffer_, getStateResponseMaxSize_);
    }
}

void FuncGroupJob::StackDataGetStateFinished::StoreData(::bosch::vrte::exm::StateClientResult result, char* getStateResponseBuffer, uint32_t getStateResponseMaxSize, ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    doCall = true;
    caller_ = caller;
    result_ = result;
    getStateResponseBuffer_ = getStateResponseBuffer;
    getStateResponseMaxSize_ = getStateResponseMaxSize;
}

void FuncGroupJob::StackDataGetExecutionErrorFinished::CheckCallGetExecutionErrorFinished()
{
    caller_->GetExecutionErrorFinished(result_, getExecutionErrorResponseBuffer_, getExecutionErrorResponseMaxSize_);
}

void FuncGroupJob::StackDataGetExecutionErrorFinished::StoreData(::bosch::vrte::exm::StateClientResult result, char* getExecutionErrorResponseBuffer, uint32_t getExecutionErrorResponseMaxSize, ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    caller_ = caller;
    result_ = result;
    getExecutionErrorResponseBuffer_ = getExecutionErrorResponseBuffer;
    getExecutionErrorResponseMaxSize_ = getExecutionErrorResponseMaxSize;
}

} // namespace exm
