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

/// @file      FuncGroupJob.cpp
/// @brief     Definition of FuncGroupJob
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz

#include "fgclt/FuncGroupJob.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "utils/Array.hpp"
#include "utils/Try.hpp"
#include "utils/MutexGuard.hpp"
#include "ara/core/string.h"

namespace exm
{

FuncGroupJob::FuncGroupJob()
        : utils::ITimeoutNotificator(),
          jobState(JobState::NOT_INITIALIZED),
          transactionId(0U),
          getStateResponseBuffer(nullptr),
          getStateResponseMaxSize(0U),
          getExecutionErrorResponseBuffer(),
          getExecutionErrorResponseMaxSize(),
          ipcTimeout(nullptr),
          caller(nullptr),
          stateMutex(),
          pendingResponses(0U),
          failedTransitions(0U),
          channel(nullptr),
          getStateTimeoutTime(),
          nextTimeNotifyIsForResend(false),
          funcGroupBuffer()
{
    (void)memset(funcGroupBuffer, 0, sizeof(funcGroupBuffer)); // PRQA S 4127 # only initializing buffer in ctor body
}

void FuncGroupJob::Cancel()
{
    LOCK(stateMutex, "FuncGroupJob::Cancel: Mutex acquisition failed.", );
    (void)ipcTimeout->Cancel();
    jobState = JobState::IDLE;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::CheckFinishGetState(
        uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
{
    StackDataGetStateFinished stackObjGetState;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType res = StdReturnType::GENERAL_ERROR;
    {
        LOCK(stateMutex, "FuncGroupJob::CheckFinishGetState: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
        res = InsideCheckFinishGetState(transactionId_, result, funcGroup, funcGroupState, stackObjGetState);
    }
    stackObjGetState.CheckCallGetStateFinished();
    return res;
}

void FuncGroupJob::FinishGetState(
        ::bosch::vrte::exm::StateClientResult result, const char* funcGroupState, StackDataGetStateFinished& stackObjGetState)
{
    // Beyond this point nullptr checks for caller and timeout objects are not necessary,
    // as state can only be reached if references are set.
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
    uint32_t maxStringLength = static_cast<uint32_t>(strnlen(funcGroupState, utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH));

    // Use getStateResponseBuffer as an array reference to enable indexing without MISRA warnings
    auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getStateResponseBuffer);

    //+1 is to add a trailing \0, even though we also pass size.
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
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
    // The job is reset to IDLE state a little later than the callback,
    // so there is a short gap in which notification was called, but job is not available yet.
    stackObjGetState.StoreData(result, stateResponseBuffer, maxStringLength, caller);
    jobState = JobState::IDLE;
}

void FuncGroupJob::FinishGetExecutionError(
        ::bosch::vrte::exm::StateClientResult result, const char* process, StackDataGetExecutionErrorFinished& stackObjGetExecutionError)
{
    // Beyond this point nullptr checks for caller and timeout objects are not necessary,
    // as state can only be reached if references are set.
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
    uint32_t maxStringLength = static_cast<uint32_t>(strnlen(process, utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME));

    // Use getExecutionErrorResponseBuffer as an array reference to enable indexing without MISRA warnings
    auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getExecutionErrorResponseBuffer);

    //+1 is to add a trailing \0, even though we also pass size.
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
    if ((maxStringLength + 1U) > getExecutionErrorResponseMaxSize)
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
    // The job is reset to IDLE state a little later than the callback,
    // so there is a short gap in which notification was called, but job is not available yet.
    stackObjGetExecutionError.StoreData(result, stateResponseBuffer, maxStringLength, caller);
    jobState = JobState::IDLE;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::CheckFinishGetExecutionError(
        uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* process)
{
    StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::CheckFinishSetState(
        uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
{
    StackDataSetStateFinished stackObjSetState;
    StackDataSetStatePartFinished stackObjSetStatePart;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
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
    StdReturnType result = ipcTimeout->Start(fgclt::config::defaultGetStateTimeoutMs, *this, nullptr);

    if (result != StdReturnType::OK)
    {
        auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getStateResponseBuffer);
        stateResponseBuffer[0] = '\0';
        stackObjGetState.StoreData(::bosch::vrte::exm::StateClientResult::FAILED, getStateResponseBuffer, 0U, caller);
        jobState = JobState::IDLE;
        return;
    }

    PipcMessageSTM getStateMsg{receivedTransactionId, PipcMessageSTM::MessageType::GET_STATE, funcGroupBuffer};
    result = channel->SendMessage(getStateMsg);
    static_cast<void>(getStateMsg);

    if (result == StdReturnType::OK)
    {
        DEBUG_INFO("FuncGroupJob::TimeoutNotification: Resending GetState successful.");
        jobState = JobState::WAIT_FOR_GET_STATE_BLOCKING;
    }
// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover else condition as SendMessage is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
    #    pragma CTC SKIP
    #endif
    else
    {
        // Abort

        // Use getStateResponseBuffer as an array reference to enable indexing without MISRA warnings
        auto& stateResponseBuffer = exm::utils::PtrToArrayRef(getStateResponseBuffer);
        stateResponseBuffer[0] = '\0';
        stackObjGetState.StoreData(::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR, getStateResponseBuffer, 0U, caller);
        (void)ipcTimeout->Cancel();
        jobState = JobState::IDLE;
    }
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on 
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::InsideCheckFinishGetState(
        uint8_t transactionId_,
        ::bosch::vrte::exm::StateClientResult result,
        const char* funcGroup,
        const char* funcGroupState,
        StackDataGetStateFinished& stackObjGetState)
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
        // Retry getting GetState message.
        utils::Time temp;
        if (temp.Now() != StdReturnType::OK)
        {
            log::Log(Severity::ERROR, "FuncGroupJob::CheckFinishGetState: Fatal error in getting time.");
            FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
            return StdReturnType::OK;
        }

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupJob::CheckFinishGetState: Now is %ld", temp.getMs()));

        DEBUG_INFO_F(log_message.AsStr());
        if (!getStateTimeoutTime.GreaterOrEqualThan(temp))
        {
            // Time is up, no retry
            FinishGetState(::bosch::vrte::exm::StateClientResult::TIMEOUT, funcGroupState, stackObjGetState);
        }
        else
        {
            DEBUG_INFO("FuncGroupJob::CheckFinishGetState: Repeating getState due to blocking request.");
            // Time is not up yet, so try again.
            StdReturnType localResult = ipcTimeout->Cancel();
            // Ignore normal failures, may happen due to race with timeout.
            if (StdReturnType::FATAL_ERROR == localResult)
            {
                log::Log(Severity::ERROR, "FuncGroupJob::CheckFinishGetState: Fatal error in timeout cancellation.");
                FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
                return StdReturnType::OK;
            }
            // Remember function group for resending
            size_t length = strnlen(funcGroup, sizeof(funcGroupBuffer));
            (void)memcpy(funcGroupBuffer, funcGroup, length); // PRQA S 4127 # Can be ignored as only updating buffer by copy operation.
            nextTimeNotifyIsForResend = true;
            localResult = ipcTimeout->Start(static_cast<uint32_t>(fgclt::config::waitTimeBetweenBlockingGetStatesMs), *this, nullptr);
            if (localResult != StdReturnType::OK)
            {
                // Abort
                FinishGetState(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupState, stackObjGetState);
            }
            else
            {
                // clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UUT can not cover false state as jobstate is checked before and always WAIT_FOR_GET_STATE_BLOCKING>
                #    pragma CTC SKIP
                #endif
                if (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState)
                {
                    jobState = JobState::WAIT_FOR_RESEND;
                }
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on 
                // No statements beyond this point!
            }
        }
        static_cast<void>(temp);
    }
    return StdReturnType::OK;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::InsideCheckFinishSetState(
        uint8_t transactionId_,
        ::bosch::vrte::exm::StateClientResult result,
        const char* funcGroup,
        const char* funcGroupState,
        StackDataSetStateFinished& stackObjSetState,
        StackDataSetStatePartFinished& stackObjSetStatePart)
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
    if (0U == pendingResponses)
    {
        log::Log(Severity::WARN, "FuncGroupJob::CheckFinishSetState: No more responses expected.");
        return StdReturnType::OK;
    }

    // Beyond this point nullptr checks for caller and timeout objects are not necessary,
    // as state can only be reached if references are set.
    if (result != ::bosch::vrte::exm::StateClientResult::OK)
    {
        failedTransitions++;
    }

    stackObjSetStatePart.StoreData(result, funcGroup, funcGroupState, caller);

    // Check for 0 is already done above.
    pendingResponses--;
    if (0U == pendingResponses)
    {
        // Continue even if the timeout cancellation failed, we still need to report back
        (void)ipcTimeout->Cancel();
        /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
        ::bosch::vrte::exm::StateClientResult overallResult =
                (0U == failedTransitions ? ::bosch::vrte::exm::StateClientResult::OK : ::bosch::vrte::exm::StateClientResult::FAILED);
        stackObjSetState.StoreData(overallResult, failedTransitions, caller);
        jobState = JobState::IDLE;
    }
    return StdReturnType::OK;
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::InsideCheckFinishGetExecutionError(
        uint8_t transactionId_,
        ::bosch::vrte::exm::StateClientResult result,
        const char* funcGroup,
        const char* process,
        StackDataGetExecutionErrorFinished& stackObjGetExecutionError)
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

    (void)funcGroup;
    return StdReturnType::OK;
}

StdReturnType FuncGroupJob::InitJob(utils::ITimeoutServer& timeoutServer, utils::PipcChannelSTM& channel_)
{
    LOCK(stateMutex, "FuncGroupJob::InitJob: Mutex acquisition failed.", StdReturnType::FATAL_ERROR);
    if (JobState::NOT_INITIALIZED != jobState)
    {
        return StdReturnType::INVALID_STATE;
    }

    channel = &channel_;
    StdReturnType result = timeoutServer.GetNew(ipcTimeout);

    if (StdReturnType::OK == result)
    {
        jobState = JobState::IDLE;
    }
    return result;
}

StdReturnType
FuncGroupJob::PrepareSetState(uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, uint32_t nrOfTransitionRequests)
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::PrepareGetState(
        uint8_t transactionId_,
        ::bosch::vrte::exm::IStateClientNotificator& caller_,
        char* responseBuffer,
        uint32_t responseBufferSize,
        bool isBlocking,
        uint32_t timeoutMs)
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
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    if (isBlocking)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FuncGroupJob::PrepareGetState: Blocking job with %lu ms.", timeoutMs));

        DEBUG_INFO_F(log_message.AsStr());
        TRY(getStateTimeoutTime.Now());

        exm::log::MessageString log_message1;
        static_cast<void>(log_message1.TryPrintIntoAsFarAsPossible("FuncGroupJob::PrepareGetState: Now is %lu.", getStateTimeoutTime.getMs()));
        DEBUG_INFO_F(log_message1.AsStr());
        // clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as Accumulate is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
        #    pragma CTC SKIP
        #endif
        TRY(getStateTimeoutTime.Accumulate(timeoutMs));
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on 
        exm::log::MessageString log_message2;
        static_cast<void>(log_message2.TryPrintIntoAsFarAsPossible("FuncGroupJob::PrepareGetState: Ends at %lu.", getStateTimeoutTime.getMs()));
        DEBUG_INFO_F(log_message2.AsStr());
    }
    // Use timeout to check IPC timeout here.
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupJob::PrepareGetExecutionError(
        uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, char* responseBuffer, uint32_t responseBufferSize)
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

    // Use timeout to check IPC timeout here.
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
    StackDataGetExecutionErrorFinished stackObjGetExecutionError;
    {
        LOCK(stateMutex, "FuncGroupJob::TimeoutNotification: Mutex acquisition failed.", );
        if (!((JobState::WAIT_FOR_SET_STATE == jobState) || (JobState::WAIT_FOR_GET_STATE == jobState)
              || (JobState::WAIT_FOR_GET_STATE_BLOCKING == jobState) || (JobState::WAIT_FOR_RESEND == jobState)
              || (JobState::WAIT_FOR_GET_EXECUTION_ERROR == jobState)))
        {
            return; // StdReturnType::INVALID_STATE;
        }
        // WA to remove compiler warning for unused param
        (void)userData;
        // Check state first.

        // Handle resending of get state message, if necessary.
        if (JobState::WAIT_FOR_RESEND == jobState)
        {
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            ResendGetStateMessage(transactionId, stackObjGetState);
        }
        else
        {
            // Handle normal timeout
            DEBUG_INFO("FuncGroupJob::TimeoutNotification: Timeout.");

            ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::TIMEOUT;

            if (jobState == JobState::WAIT_FOR_GET_STATE_BLOCKING || jobState == JobState::WAIT_FOR_GET_STATE)
            {
                stackObjGetState.StoreData(result, getStateResponseBuffer, getStateResponseMaxSize, caller);
            }
            else if (jobState == JobState::WAIT_FOR_SET_STATE)
            {
                stackObjSetState.StoreData(result, failedTransitions + pendingResponses, caller);
            }
            // clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover else condition as jobstate is checked before>
            #    pragma CTC SKIP
            #endif
            else if (jobState == JobState::WAIT_FOR_GET_EXECUTION_ERROR)
            {
                stackObjGetExecutionError.StoreData(result, nullptr, 0U, caller);
            }
            else
            {
                log::Log(Severity::WARN, "FuncGroupJob::TimeoutNotification: Invalid job type.");
            }
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            jobState = JobState::IDLE;
        }
    }
    stackObjGetState.CheckCallGetStateFinished();
    stackObjSetState.CheckCallSetStateFinished();
    stackObjGetExecutionError.CheckCallGetExecutionErrorFinished();
}

void FuncGroupJob::StackDataSetStateFinished::CheckCallSetStateFinished()
{
    if (doCall)
    {
        caller_->SetStateFinished(result_, nrOfFailedTransitions_);
    }
}

void FuncGroupJob::StackDataSetStateFinished::StoreData(
        ::bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions, ::bosch::vrte::exm::IStateClientNotificator* caller)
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
void FuncGroupJob::StackDataSetStatePartFinished::StoreData(
        ::bosch::vrte::exm::StateClientResult result,
        const char* funcGroup,
        const char* funcGroupState,
        ::bosch::vrte::exm::IStateClientNotificator* caller)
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
void FuncGroupJob::StackDataGetStateFinished::StoreData(
        ::bosch::vrte::exm::StateClientResult result,
        char* getStateResponseBuffer,
        uint32_t getStateResponseMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    doCall = true;
    caller_ = caller;
    result_ = result;
    getStateResponseBuffer_ = getStateResponseBuffer;
    getStateResponseMaxSize_ = getStateResponseMaxSize;
}

void FuncGroupJob::StackDataGetExecutionErrorFinished::CheckCallGetExecutionErrorFinished()
{
    if (doCall)
    {
        caller_->GetExecutionErrorFinished(result_, getExecutionErrorResponseBuffer_, getExecutionErrorResponseMaxSize_);
    }
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
void FuncGroupJob::StackDataGetExecutionErrorFinished::StoreData(
        ::bosch::vrte::exm::StateClientResult result,
        char* getExecutionErrorResponseBuffer,
        uint32_t getExecutionErrorResponseMaxSize,
        ::bosch::vrte::exm::IStateClientNotificator* caller)
{
    doCall = true;
    caller_ = caller;
    result_ = result;
    getExecutionErrorResponseBuffer_ = getExecutionErrorResponseBuffer;
    getExecutionErrorResponseMaxSize_ = getExecutionErrorResponseMaxSize;
}

} // namespace exm
