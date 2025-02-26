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
//
/// @file      FuncGroupJob.hpp
/// @brief     Declaration of Job on client side.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Bastian Baetz
//====================================================================================

#ifndef EXM_FGCLT_FUNCGROUPJOB_HPP_INCLDUED
#define EXM_FGCLT_FUNCGROUPJOB_HPP_INCLDUED

#include "bosch/vrte/exm/IStateClientNotificator.hpp"
#include "utils/IChannel.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "utils/PipcMessageSTM.hpp"
#include "utils/ITimeout.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/Mutex.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/Time.hpp"

namespace exm
{

/// @brief This class stores and handles states of pending requests.
/// Maintains ITimeout elements and implements ITimeoutNotificator
/// to monitor timeout of requests.
/// Also, the class maintains a jobState to indicate if it is initialized and if
/// it is currently in use. Setting a new state is mutex protected, which is
/// used to make FuncGroupJob thread safe.
/// The class serves for both handling get and set state requests.
class FuncGroupJob : public utils::ITimeoutNotificator
{
public:
    /// @brief Definition of job states.
    enum class JobState : uint8_t
    {
        NOT_INITIALIZED = 0,         ///< Job was not yet initialized and can't be used.
        IDLE,                        ///< Job is available to be used.
        WAIT_FOR_SET_STATE,          ///< Job waits for set state message.
        WAIT_FOR_GET_STATE,          ///< Job waits for get state message.
        WAIT_FOR_GET_STATE_BLOCKING, ///< Job waits for get state message and is blocking.
        WAIT_FOR_RESEND,             ///< Job waits for resend.
        WAIT_FOR_GET_EXECUTION_ERROR ///< Job waits for getExecutionError message.
    };

    /// @brief Default constructor.
    /// Job can only be used after InitJob was called.
    FuncGroupJob();

    /// @brief Empty destructor.
    ~FuncGroupJob() override = default;

    /// @brief copy construction not needed
    FuncGroupJob(const FuncGroupJob&) = delete;

    /// @brief copy assignment not needed
    FuncGroupJob& operator=(const FuncGroupJob&) = delete;

    // rule of five
    FuncGroupJob(FuncGroupJob&&) = delete;
    FuncGroupJob& operator=(FuncGroupJob&&) = delete;

    /// @brief Implementation of the timeout notification call.
    /// If call is received, the original caller is notified
    /// and the job is cleared.
    /// State transition: from JobState::WAIT_FOR_SET_STATE / JobState::WAIT_FOR_GET_STATE /
    /// JobState::WAIT_FOR_GET_STATE_BLOCKING to JobState::IDLE
    /// or JobState::WAIT_FOR_RESEND to JobState::WAIT_FOR_GET_STATE_BLOCKING.
    /// @param[in] userData  Not used.
    void TimeoutNotification(void* userData) override;

    /// @brief Initialization of a single job.
    /// Sets the transaction id of the job and uses
    /// the passed timeoutServer to get two ITimeout elements
    /// for timeout monitoring.
    /// State transition: from JobState::NOT_INITIALIZED to JobState::IDLE.
    /// @param[in] timeoutServer The timeoutServer to get timeout elements.
    /// @param[in] channel_ The channel used to send or receive messages
    /// @return OK on success, an error code if job was already initialized or if timeout server failed.
    StdReturnType InitJob(utils::ITimeoutServer& timeoutServer, utils::PipcChannelSTM& channel_);

    /// @brief Use the job to handle a set state call.
    /// Remembers the client to inform and initiates timeout.
    /// State transition: on success: from JobState::IDLE to JobState::WAIT_FOR_SET_STATE.
    /// @param[in] transactionId_ id of the transaction
    /// @param[in] nrOfTransitionRequests Nr of requests which are embedded in this call.
    /// @param[in] caller_ The caller to inform of completion.
    /// @return OK on success, error code if starting timeout failed.
    StdReturnType
    PrepareSetState(uint8_t transactionId_, ::bosch::vrte::exm::IStateClientNotificator& caller_, uint32_t nrOfTransitionRequests);

    /// @brief Use the job to handle a get state call.
    /// Used for both blocking and non-blocking variant.
    /// Remembers the client to inform and initiates timeouts.
    /// Also remembers buffer and buffer size to store get state response.
    /// State transition: on success: from JobState::IDLE to JobState::WAIT_FOR_GET_STATE if blocking is false
    /// or JobState::IDLE to JobState::WAIT_FOR_GET_STATE_BLOCKING if blocking is true.
    /// On error: from RESERVED to JobState::IDLE via IN_PREPARATION.
    /// @param[in] transactionId_        ID of the transaction
    /// @param[in] caller_               The caller to inform of completion.
    /// @param[out] responseBuffer       The buffer to store the function group state.
    /// @param[in] responseBufferSize    The maximum allowed size of the state string.
    /// @param[in] isBlocking            Flag to indicate if blocking variant is used.
    /// @param[in] timeoutMs             The timeout for the blocking variant.
    /// @return OK on success, error code if starting timeout failed.
    StdReturnType PrepareGetState(
            uint8_t transactionId_,
            ::bosch::vrte::exm::IStateClientNotificator& caller_,
            char* responseBuffer,
            uint32_t responseBufferSize,
            bool isBlocking,
            uint32_t timeoutMs = 0U);

    /// @brief Use the job to handle a FuncGroupClient::GetExecutionError call.
    /// Remembers the buffer and buffer size to store FuncGroupClient::GetExecutionError response.
    /// State transition: on success: from JobState::IDLE to JobState::WAIT_FOR_GET_EXECUTION_ERROR.
    /// On error: from RESERVED to IDLE via IN_PREPARATION.
    /// @param[in] transactionId_        ID of the transaction
    /// @param[in] caller_               The caller to inform of completion.
    /// @param[out] responseBuffer       The buffer to store the process name.
    /// @param[in] responseBufferSize    The maximum allowed size of the process string.
    /// @return OK on success, error code if starting timeout failed.
    StdReturnType PrepareGetExecutionError(
            uint8_t transactionId_,
            ::bosch::vrte::exm::IStateClientNotificator& caller_,
            char* responseBuffer,
            uint32_t responseBufferSize);

    /// @brief Method to cancel a transition.
    /// Cancels timers and resets jobState, but does not notify caller.
    /// State transition: to IDLE.
    void Cancel();

    /// @brief Method to check if a get state transition can finish.
    /// For a normal get state call, this method essentially calls FinishGetState.
    /// If the job handles a blocking get state call, it checks if the blocking time
    /// has expired and initiates resending the request if not.
    /// Resending happens by starting a new timeout and setting the nextTimeNotifyIsForResend flag.
    /// If something goes wrong (essentially an error with the timeout object), the job is aborted.
    /// State transition 1: from JobState::WAIT_FOR_GET_STATE to JobState::IDLE.
    /// State transition 2: from JobState::WAIT_FOR_GET_STATE_BLOCKING to JobState::IDLE or to JobState::WAIT_FOR_RESEND.
    /// @param[in] transactionId_    ID of the transaction
    /// @param[in] result            Result of the get state call.
    /// @param[in] funcGroup         Pointer to the returned funcGroup
    /// @param[in] funcGroupState    Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType CheckFinishGetState(
            uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState);

    /// @brief Method to check if a set state transition is done.
    /// Notifies the original caller about partial results.
    /// State transition: on success: from JobState::WAIT_FOR_SET_STATE to JobState::IDLE.
    /// @param[in] transactionId_   ID of the transaction
    /// @param[in] result           Result of the set state call.
    /// @param[in] funcGroup        Pointer to the returned funcGroup. Shall be "" if result != OK.
    /// @param[in] funcGroupState   Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType CheckFinishSetState(
            uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState);

    /// @brief Method to check if a FuncGroupClient::GetExecutionError transition can finish.
    /// For a normal FuncGroupClient::GetExecutionError call, this method essentially calls
    /// FuncGroupClient::FinishGetExecutionError.
    /// Resending happens by starting a new timeout and setting the nextTimeNotifyIsForResend flag.
    /// If something goes wrong (essentially an error with the timeout object), the job is aborted.
    /// State transition : from JobState::WAIT_FOR_GET_EXECUTION_ERROR to JobState::IDLE.
    /// @param[in] transactionId_    ID of the transaction
    /// @param[in] result            Result of the get state call.
    /// @param[in] funcGroup         Pointer to the returned funcGroup
    /// @param[in] process    Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType CheckFinishGetExecutionError(
            uint8_t transactionId_, ::bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* process);

private:
    /// @brief Inner class to store SetStateFinished data in stack in order to avoid callbacks under lock
    class StackDataSetStateFinished
    {
    public:
        /// @brief Method to trigger the SetStateFinished callback with previously stored data
        void CheckCallSetStateFinished();

        /// @brief Method in which data is stored on the stack which is later passed to callback
        /// @param[in] result Result argument of the SetStateFinished call
        /// @param[in] nrOfFailedTransitions nrOfFailedTransitions of the SetStateFinished call
        /// @param[in] caller Caller which triggers the SetStateFinished callback
        void StoreData(
                ::bosch::vrte::exm::StateClientResult result,
                uint32_t nrOfFailedTransitions,
                ::bosch::vrte::exm::IStateClientNotificator* caller);

    private:
        bool doCall = false;                                    ///< flag whether SetStateFinished has to be called or not
        ::bosch::vrte::exm::StateClientResult result_{};        ///< result argument for SetStateFinished()
        uint32_t nrOfFailedTransitions_{};                      ///< nrOfFailedTransitions argument for SetStateFinished
        ::bosch::vrte::exm::IStateClientNotificator* caller_{}; ///< caller which calls the callback
    };

    /// @brief Inner class to store SetStatePartFinished data in stack in order to avoid callbacks under lock
    class StackDataSetStatePartFinished
    {
    public:
        /// @brief Method to trigger the SetStatePartFinished callback with previously stored data
        void CheckCallSetStatePartFinished();

        /// @brief Method in which data is stored on the stack which is later passed to callback
        /// @param[in] result Result argument of the SetStatePartFinished call
        /// @param[in] funcGroup funcGroup argument of the SetStatePartFinished call
        /// @param[in] funcGroupState funcGroupState argument of the SetStatePartFinished call
        /// @param[in] caller Caller which triggers the SetStatePartFinished callback
        void StoreData(
                ::bosch::vrte::exm::StateClientResult result,
                const char* funcGroup,
                const char* funcGroupState,
                ::bosch::vrte::exm::IStateClientNotificator* caller);

    private:
        bool doCall = false;                                    ///< flag whether SetStatePartFinished has to be called or not
        ::bosch::vrte::exm::StateClientResult result_{};        ///< result argument for SetStatePartFinished()
        const char* funcGroup_{};                               ///< funcGroup argument for SetStatePartFinished()
        const char* funcGroupState_{};                          ///< funcGroupState argument for SetStatePartFinished()
        ::bosch::vrte::exm::IStateClientNotificator* caller_{}; ///< caller which calls the callback
    };

    /// @brief Inner class to store GetStateFinished data in stack in order to avoid callbacks under lock
    class StackDataGetStateFinished
    {
    public:
        /// @brief Method to trigger the GetStateFinished callback with previously stored data
        void CheckCallGetStateFinished();

        /// @brief Method in which data is stored on the stack which is later passed to callback
        /// @param[in] result Result argument of the GetStateFinished call
        /// @param[in] getStateResponseBuffer argument getStateResponseBuffer of the GetStateFinished call
        /// @param[in] getStateResponseMaxSize argument of the GetStateFinished call
        /// @param[in] caller Caller which triggers the GetStateFinished callback
        void StoreData(
                ::bosch::vrte::exm::StateClientResult result,
                char* getStateResponseBuffer,
                uint32_t getStateResponseMaxSize,
                ::bosch::vrte::exm::IStateClientNotificator* caller);

    private:
        bool doCall = false;                                    ///< flag whether SetStatePartFinished has to be called or not
        ::bosch::vrte::exm::StateClientResult result_{};        ///< result argument for GetStateFinished()
        char* getStateResponseBuffer_{};                        ///< getStateResponseBuffer argument for GetStateFinished()
        uint32_t getStateResponseMaxSize_{};                    ///< getStateResponseMaxSize argument for GetStateFinished()
        ::bosch::vrte::exm::IStateClientNotificator* caller_{}; ///< caller which calls the callback
    };

    /// @brief Inner class to store GetExecutionErrorFinished data in stack in order to avoid callbacks under lock
    class StackDataGetExecutionErrorFinished
    {
    public:
        /// @brief Method to trigger the GetExecutionErrorFinished callback with previously stored data
        void CheckCallGetExecutionErrorFinished();

        /// @brief Method in which data is stored on the stack which is later passed to callback
        /// @param[in] result Result argument of the GetExecutionErrorFinished call
        /// @param[in] getExecutionErrorResponseBuffer argument getExecutionErrorResponseBuffer of the GetExecutionErrorFinished call
        /// @param[in] getExecutionErrorResponseMaxSize argument of the GetExecutionErrorFinished call
        /// @param[in] caller Caller which triggers the GetExecutionErrorFinished callback
        void StoreData(
                ::bosch::vrte::exm::StateClientResult result,
                char* getExecutionErrorResponseBuffer,
                uint32_t getExecutionErrorResponseMaxSize,
                ::bosch::vrte::exm::IStateClientNotificator* caller);

    private:
        bool doCall = false;                             ///< flag whether GetExecutionErrorFinished has to be called or not
        ::bosch::vrte::exm::StateClientResult result_{}; ///< result argument for GetExecutionErrorFinished()
        char* getExecutionErrorResponseBuffer_{};        ///< getExecutionErrorResponseBuffer_ argument for GetExecutionErrorFinished()
        uint32_t getExecutionErrorResponseMaxSize_{};    ///< getExecutionErrorResponseMaxSize_ argument for GetExecutionErrorFinished()
        ::bosch::vrte::exm::IStateClientNotificator* caller_{}; ///< caller which calls the callback
    };

    /// @brief Inner logic of FuncGroupJob::CheckFinishGetState.
    /// For a normal get state call, this method essentially calls FinishGetState.
    /// If the job handles a blocking get state call, it checks if the blocking time
    /// has expired and initiates resending the request if not.
    /// Resending happens by starting a new timeout and setting the nextTimeNotifyIsForResend flag.
    /// If something goes wrong (essentially an error with the timeout object), the job is aborted.
    /// State transition 1: from JobState::WAIT_FOR_GET_STATE to JobState::IDLE.
    /// State transition 2: from JobState::WAIT_FOR_GET_STATE_BLOCKING to JobState::IDLE or to JobState::WAIT_FOR_RESEND.
    /// @param[in] transactionId_    ID or the transaction
    /// @param[in] result            Result of the get state call.
    /// @param[in] funcGroup         Pointer to the returned funcGroup
    /// @param[in] funcGroupState    Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @param[out] stackObjGetState Capture the state.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType InsideCheckFinishGetState(
            uint8_t transactionId_,
            ::bosch::vrte::exm::StateClientResult result,
            const char* funcGroup,
            const char* funcGroupState,
            StackDataGetStateFinished& stackObjGetState);

    /// @brief Inner logic of FuncGroupJob::CheckFinishSetState.
    /// Notifies the original caller about partial results.
    /// State transition: on success: from WAIT_FOR_SET_STATE to IDLE.
    /// @param[in] transactionId_   ID of the transaction
    /// @param[in] result           Result of the set state call.
    /// @param[in] funcGroup        Pointer to the returned funcGroup. Shall be "" if result != OK.
    /// @param[in] funcGroupState   Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType InsideCheckFinishSetState(
            uint8_t transactionId_,
            ::bosch::vrte::exm::StateClientResult result,
            const char* funcGroup,
            const char* funcGroupState,
            StackDataSetStateFinished& stackObjSetState,
            StackDataSetStatePartFinished& stackObjSetStatePart);

    /// @brief Inner logic of FuncGroupJob::CheckFinishGetExecutionError.
    /// Notifies the original caller about partial results.
    /// State transition: on success: from JobState::WAIT_FOR_GET_EXECUTION_ERROR to JobState::IDLE.
    /// @param[in] transactionId_   ID of the transaction
    /// @param[in] result           Result of the set state call.
    /// @param[in] funcGroup        Pointer to the returned funcGroup. Shall be "" if result != OK.
    /// @param[in] process   Pointer to the returned process. Shall be "" if result != OK.
    /// @return INVALID_STATE if method is called from an invalid state, OK otherwise
    StdReturnType InsideCheckFinishGetExecutionError(
            uint8_t transactionId_,
            ::bosch::vrte::exm::StateClientResult result,
            const char* funcGroup,
            const char* process,
            StackDataGetExecutionErrorFinished& stackObjGetExecutionError);

    /// @brief Method to atomically send a get state message and change the job's state.
    /// If not done under a lock, there's a race condition between reception of the next message and
    /// changing the state.
    /// @param[in] receivedTransactionId Safely checked-out transaction ID.
    /// @param[out] stackObjGetState Capture the state.
    void ResendGetStateMessage(uint8_t receivedTransactionId, StackDataGetStateFinished& stackObjGetState);

    /// Notifies the original caller about the result.
    /// Can finish either successfully or not. However, the method does not
    /// distinguish these cases.
    /// Copies funcGroupState into the previously provided buffer.
    /// If fGStateLength does not fit into the provided buffer, the response
    /// is truncated to the available buffer size.
    /// State transition: to IDLE.
    /// @param[in] result            Result of the get state call.
    /// @param[in] funcGroupState    Pointer to the returned funcGroupState. Shall be "" if result != OK.
    /// @param[out] stackObjGetState Capture the state.
    void
    FinishGetState(::bosch::vrte::exm::StateClientResult result, const char* funcGroupState, StackDataGetStateFinished& stackObjGetState);

    /// Notifies the original caller about the result.
    /// Can finish either successfully or not. However, the method does not
    /// distinguish these cases.
    /// Copies process name into the previously provided buffer.
    /// If process Length does not fit into the provided buffer, the response
    /// is truncated to the available buffer size.
    /// State transition: to IDLE.
    /// @param[in] result     Result of the FuncGroupClient::GetExecutionError call.
    /// @param[in] process    Pointer to the returned process name. Shall be "" if result != OK.
    /// @param[out] stackObjGetExecutionError Capture the state.
    void FinishGetExecutionError(
            ::bosch::vrte::exm::StateClientResult result,
            const char* process,
            StackDataGetExecutionErrorFinished& stackObjGetExecutionError);

    JobState jobState; ///< The current job state.

    uint8_t transactionId; ///< Current transaction ID of the job.

    char* getStateResponseBuffer; ///< Pointer to a provided response buffer for a get state call.

    uint32_t getStateResponseMaxSize; ///< Maximum size of the provided buffer.

    char* getExecutionErrorResponseBuffer; ///< Pointer to a provided response buffer for a FuncGroupClient::GetExecutionError call.

    uint32_t getExecutionErrorResponseMaxSize; ///< Maximum size of the provided buffer.

    utils::ITimeout* ipcTimeout; ///< Timeout used to monitor a request.

    ::bosch::vrte::exm::IStateClientNotificator* caller; ///< Pointer to the initiator of the request.

    utils::Mutex stateMutex; ///< Mutex to safely change state.

    uint32_t pendingResponses; ///< Nr of pending responses which need to arrive before the job is done.

    uint32_t failedTransitions; ///< Nr of transition parts that failed in that job.

    utils::PipcChannelSTM* channel; ///< Channel to send repetitive GetState messages to.

    utils::Time getStateTimeoutTime; ///< Dedicated time element, to identify when the getStateTimeout call has expired.

    bool nextTimeNotifyIsForResend; ///< Flag to identify if timeout notification was for resending a get state call.

    char funcGroupBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]; ///< Name of Function Group to remember for resending get state call.
};

} // namespace exm

#endif // EXM_FGCLT_FUNCGROUPJOB_HPP_INCLDUED
