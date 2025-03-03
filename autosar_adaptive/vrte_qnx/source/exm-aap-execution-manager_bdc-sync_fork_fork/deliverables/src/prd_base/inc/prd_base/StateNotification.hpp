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

/// @file        StateNotification.hpp
/// @brief       Definition of the StateNotification class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef _STATENOTIFICATION_HPP_INCLUDED
#define _STATENOTIFICATION_HPP_INCLUDED

// interfaces
#include "prd_base/ProcessDriverConfig.hpp"
#include "rep/ICriticalError.hpp"
#include "apl/IProcess.hpp"

#include "utils/RingBuffer.hpp"
#include "utils/Expectations.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Thread.hpp"

#include <atomic>

namespace exm
{
namespace prd
{

/// @brief Tracks the state of processes and report them to the upper layer.
/* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class StateNotification : public utils::ICondition, public utils::IThread
{
public:
    /// @brief Type of the state change
    enum class Type : int8_t
    {
        UNEXPECTED = -1, ///< Unecpected state change was detected
        RUNNING = 0,     ///< Report running was detected
        TERMINATING = 1, ///< Report terminating was detected
        TERMINATED = 2   ///< Report terminated was detected
    };

    /// @brief Default constructor deleted.
    StateNotification() = delete;

    /// @brief prevent copy construction
    StateNotification(const StateNotification& other) = delete;

    /// @brief prevent copy assignment
    StateNotification& operator=(const StateNotification& other) = delete;

    // rule of five
    StateNotification(StateNotification&& other) = delete;
    StateNotification& operator=(StateNotification&& other) = delete;

    /// @brief Constructor
    /// @param repRef reference to the Error Reportter
    StateNotification(rep::ICriticalError& repRef);

    /// @brief Destructor
    ~StateNotification() override = default;

    /// @brief Start the state notificator
    /// @warning The provided `iproc` needs to outlive the thread started here.
    /// Make sure `Cancel` and `Join` are called before the lifetime of the
    /// `iproc` ends.
    /// @param iproc reference to the IProcess interface
    /// @return OK for success
    StdReturnType Start(apl::IProcess& iproc);

    /// @brief Join the state notificator
    /// @return OK for success
    StdReturnType Join();

    /// @brief Cancel the state notificator
    /// @return OK for success
    StdReturnType Cancel();

    /// @brief Send a Process state change to the state notificator
    /// @param appid_ Application for which we report
    /// @param type_ Type of the report
    /// @return OK for success
    StdReturnType Send(AppInstId appid_, Type type_);

    /// @brief Send a Process state change to the state notificator, with termination information
    /// @param appid_ Application for which we report
    /// @param type_ Type of the report
    /// @param termState_ Termination state
    /// @param info_ Termination siginfo_t
    /// @return OK for success
    StdReturnType Send(AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_);

private:
    /// @brief Message format for send/receive
    class Message
    {
    public:
        /// @brief Default constructor
        Message() : info(), appid(AppInstId::INVALID), type(Type::UNEXPECTED), termState(apl::IProcess::AppTermState::TERM_FAILURE) {}

        /// @brief Constructor
        /// @param appid_ Reference for the Application id for which a state change needs to be
        /// notified
        /// @param type_  Reference for the Type for the state change that needs to be notified
        /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
        Message(AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_)
                : info(info_), appid(appid_), type(type_), termState(termState_)
        {
        }

        /// @brief Destructor
        ~Message() = default;

        /// @brief No copy constructor needed.
        Message(const Message&) = delete;

        /// @brief Copy assignment operator
        Message& operator=(const Message& other)
        {
            if (this != &other)
            {
                this->info = other.info;
                this->appid = other.appid;
                this->type = other.type;
                this->termState = other.termState;
            }

            return *this;
        }

        // rule of five
        Message(Message&&) = delete;
        Message& operator=(Message&& other) = delete;

        /// @brief Posix siginfo_t of the termination process
        /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
        siginfo_t info;

        /// @brief Application id for which a state change needs to be notified
        AppInstId appid;

        /// @brief Type for the state change that needs to be notified
        Type type;

        /// @brief Termination state of the Process
        apl::IProcess::AppTermState termState;
    };

    rep::ICriticalError& criticalError;                       ///< Reference to the error reporter
    apl::IProcess* iprocess;                                  ///< Pointer to the IProcess realization
    utils::Thread thread;                                     ///< Thread used for sending the report to the IProcess interface
    utils::Expectations expectation;                          ///< Expectations used for serializing the message passing
    utils::RingBuffer<Message, NOTIFICATION_RING_DEPTH> ring; ///< Ring buffer containing the messages to be notified by the thread
    bool isStarted;                                           ///< State Notificator is started
    std::atomic<bool> cancelFlag;                             ///< State Notificator is required to cancel

    /// @brief Helper to check condition.
    /// @param count internal count of the Expectactions class
    /// @return true if the expactation is fulfilled
    bool Fullfilled(int32_t count) override;

    /// @brief Handle the notification requests
    void routine() override;

    /// @brief Receive messages from the ring buffer and notify to the IProcess interface
    /// @return OK for success
    StdReturnType ReceiveAndNotify();
};
} // namespace prd
} // namespace exm

#endif
