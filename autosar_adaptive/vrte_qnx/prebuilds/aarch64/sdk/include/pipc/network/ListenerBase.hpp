//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_NETWORK_LISTENERBASE_HPP
#define PIPC_NETWORK_LISTENERBASE_HPP

#include "Socket.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/ErrorHandler.hpp"
#include "pipc/utils/Expect.hpp"
#include "pipc/utils/Optional.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <mutex>
#include <thread>

namespace pipc
{
namespace network
{
/**
 * @brief Listener base class for a PIMP socket.
 *
 * Listens on the given socket and forwards the received messages to TReceiver.
 * The listener also supports invoking an arbitrary command in the context
 * of the thread it uses to receive message from the socket.
 *
 * @remark
 * Scheduling commands is not thread-safe and needs to be protected from outside this class,
 * if more than one context wants to schedule commands concurrently.
 *
 * @tparam TReceiver The receiving component. Needs to have a receive(Socket&, Msg&) method.
 * @tparam TSocket The PIMP socket type to be used (e.g. with/without E2E protection).
 */
template<typename TReceiver, typename TSocket = Socket>
class ListenerBase
{
public:
    /** @brief Template interface used for having functional code completion. */
    using TISocket = network::TISocket<TSocket>;

    /** @brief The type of the command that can be scheduled. */
    using Command = utils::Command<void(utils::Placeholder&)>;

    /**
     * @brief Enum for acquiring the state of the listener.
     *
     * This variable is used for getting the state as well as for
     * synchronization when the command is ready to be read.
     * Extra synchronization is needed in this case to prevent a race condition
     * between setting the command and already reacting to it due to a previous
     * post to the socket's semaphore.
     */
    enum class State : uint8_t
    {
        /** @brief Not active. */
        kInit = 0,
        /** @brief Running and receiving messages. */
        kRunning,
        /** @brief Pending command to be executed. */
        kCommand,
        /** @brief Pending stop to be executed. */
        kStop
    };

    /** @brief Constructor with references to the socket & receiver. */
    ListenerBase(TSocket& socket, TReceiver& receiver)
        : socket_(static_cast<network::TISocket<TSocket>&>(socket)), receiver_(receiver), state_(State::kInit)
    {
    }

    /** @brief Default destructor. */
    ~ListenerBase() = default;

    /** @brief Copy constructor not allowed. */
    ListenerBase(const ListenerBase&) = delete;

    /** @brief Move constructor not allowed. */
    ListenerBase(ListenerBase&&) = delete;

    /** @brief Copy assignment operator not allowed. */
    ListenerBase& operator=(const ListenerBase&) = delete;

    /** @brief Move assignment operator not allowed. */
    ListenerBase& operator=(ListenerBase&&) = delete;

    /**
     * @brief Schedule a command to be executed in the context of the listener thread.
     *
     * @remark
     * Scheduling a command only works if the listener thread is already running
     * and no other command is scheduled yet.
     * Scheduling another command while the old one is not executed yet leads to
     * Undefined Behavior. It is the caller's responsibility to verify the old command
     * is finished before a new one is scheduled.
     *
     * @param command The arguments for the set command function.
     * @return bool True if the command was scheduled, false if not.
     */
    void scheduleCommand(Command command)
    {
        auto state = state_.load(std::memory_order_acquire);
        if (state != State::kRunning)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Trying to schedule a command while not in state kRunning.");
        }
        command_.set(command);
        state_.store(State::kCommand, std::memory_order_release);
        socket_.notifySelf();
    }

    /**
     * @brief Poll for an input message and call the receiver on it.
     *
     * Specialization for a socket without payload protection:
     * The message can be consumed in-place and then popped from the queue.
     *
     * @remark
     * We can use this optimization as the socket listeners are single-threaded.
     */
    // TODO: Reconsider whenever such an optimization is needed.
    // The criterium should be whether the shared memory can be trusted, not if payload
    // protection is active
    // template<e2e::E2EProtection P = TISocket::GetPayloadProtection()>
    // inline typename std::enable_if<P == e2e::E2EProtection::kNone, ReturnCode>::type poll()
    // {
    //     utils::Placeholder* msg;
    //     auto ret = socket_.try_peek(msg);
    //     if (EXPECT_LIKELY(ret == ReturnCode::kOk))
    //     {
    //         receiver_.receive(socket_, *msg);
    //         socket_.try_pop();
    //     }
    //     else
    //     {
    //         if (ret != ReturnCode::kQueueEmpty)
    //         {
    //             PIPC_LOG_ERROR() << "Listener: Queue error: " << ToString(ret) ;
    //         }
    //     }
    //     return ret;
    // }

protected:
    /**
     * @brief Poll for an input message and call the receiver on it.
     *
     * The message gets popped and checked for validity before using it.
     */
    ReturnCode poll()
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_union_object, "SCA warning triggered by std::aligned_storage in Socket::SlotStorage.", true) */
        // clang-format on
        typename Socket::SlotStorage tmp;
        auto ret = socket_.tryReceive(tmp);
        if (EXPECT_LIKELY(ret == ReturnCode::kOk))
        {
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast below:
            The locked tmp variable contains the aligned SlotStorage type that is created in the queue
            (std:aligned_storage< NBytes, 8U >::type). This ensures that the alignment at the end is also correct. In
            the following reinterpret cast, the target memory is interpreted as a more general "utils::Placeholder"
            type. This allows a general message to be received via the method call receive.
            */
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The local tmp variable is interpreted as a generic message type. See rationale.", true) */
            // clang-format on
            utils::Placeholder* msg = reinterpret_cast<utils::Placeholder*>(&tmp);
            static_cast<void>(receiver_.receive(socket_, *msg));
        }
        else
        {
            if (ret != ReturnCode::kQueueEmpty)
            {
                PIPC_LOG_ERROR() << "Listener: Queue error: " << ToString(ret);
            }
        }
        return ret;
    }

    /** @brief Listen on the socket until a closed state is recognized. */
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Using pointer because of the void type of variable ptr, ptr can not be NULL
    static void* listen(void* ptr)
    // clang-format on
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The listen() function is used as start_routine() in the pthread_create(), so it must respect the format, taking
        as input parameter a void ptr. The pthread_create() is called inside a Listener object, listen() is provided as
        the start_routine(), and the address of the Listener is passed as the argument of the start_routine(). The
        listen() function will always receive as argument an address of a Listener object.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The void pointer is converted into a pointer of ListenerBase. See rationale.", true) */
        // clang-format on
        ListenerBase* obj = reinterpret_cast<ListenerBase*>(ptr);
        do
        {
            obj->socket_.wait();
            auto state = obj->state_.load(std::memory_order_acquire);
            if (EXPECT_LIKELY(state == State::kRunning))
            {
                auto ret = obj->poll();
                // This should never happen.
                if (ret != ReturnCode::kOk)
                {
                    PIPC_LOG_ERROR() << "Listener: Expected msg, got retval: " << ToString(ret);
                }
            }
            else if (state == State::kCommand)
            {
                // Reset to kRunning before running the command.
                // We have to do this beforehand, as the thread could be halted after executing the command,
                // and a follow-up command or listener stop() would override the state in the meantime.
                obj->state_.store(State::kRunning, std::memory_order_release);
                obj->command_();
            }
            else if (state == State::kStop)
            {
                break;
            }
            else
            {
                utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Listener: Unknown state");
                break;
            }
        } while (true);
        return ptr;
    }

    /** @brief The socket that is listened on. */
    TISocket& socket_;
    /** @brief The message receiver that we forward received messages to. */
    TReceiver& receiver_;
    /** @brief An optional pending command to be executed. */
    utils::Command<void(utils::Placeholder&)> command_{};
    /** @brief Current state of the listener. */
    std::atomic<State> state_;
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_LISTENERBASE_HPP
