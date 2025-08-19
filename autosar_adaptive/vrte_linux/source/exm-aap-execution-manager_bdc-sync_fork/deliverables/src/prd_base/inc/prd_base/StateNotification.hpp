//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        StateNotification.hpp
/// @brief       Definition of the StateNotification class
/// @copyright   Robert Bosch GmbH 2018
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

namespace exm
{
namespace prd
{

/// @brief Tracks the state of processes and report them to the upper layer.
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
    /// @param rep reference to the Error Reportter
    StateNotification(rep::ICriticalError& rep);

    /// @brief Destructor
    ~StateNotification() override;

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
    StdReturnType
    Send(AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_);

private:
    /// @brief Message format for send/receive
    class Message
    {
    public:
        /// @brief Default constructor
        Message()
            : info()
            , appid(AppInstId::INVALID)
            , type(Type::UNEXPECTED)
            , termState(apl::IProcess::AppTermState::TERM_FAILURE)
        {
        }

        /// @brief Constructor
        /// @param appid_ Reference for the Application id for which a state change needs to be
        /// notified
        /// @param type_  Reference for the Type for the state change that needs to be notified
        Message(
            AppInstId appid_, Type type_, apl::IProcess::AppTermState termState_, const siginfo_t& info_)
            : info(info_), appid(appid_), type(type_), termState(termState_)
        {
        }

        /// @brief Destructor
        ~Message() {}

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
        siginfo_t info;

        /// @brief Application id for which a state change needs to be notified
        AppInstId appid;

        /// @brief Type for the state change that needs to be notified
        Type type;

        /// @brief Termination state of the Process
        apl::IProcess::AppTermState termState;
    };

    rep::ICriticalError& criticalError; ///< Reference to the error reporter
    apl::IProcess* iprocess;            ///< Pointer to the IProcess realization
    utils::Thread thread; ///< Thread used for sending the report to the IProcess interface
    utils::Expectations expectation; ///< Expectations used for serializing the message passing
    utils::RingBuffer<Message, NOTIFICATION_RING_DEPTH>
        ring;        ///< Ring buffer containing the messages to be notified by the thread
    bool isStarted;  ///< State Notificator is started
    bool cancelFlag; ///< State Notificator is required to cancel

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
}
}

#endif
