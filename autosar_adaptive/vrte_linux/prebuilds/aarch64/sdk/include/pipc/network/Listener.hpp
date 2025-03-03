/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_LISTENER_HPP
#define PIPC_NETWORK_LISTENER_HPP

#include "Socket.hpp"
#include "pipc/Logger.hpp"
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
 * @brief Listener for a PIMP socket.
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
class Listener
{
public:
    /** @brief Template interface used for having functional code completion. */
    using TISocket = network::TISocket<TSocket>;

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
    Listener(TSocket& socket, TReceiver& receiver)
        : socket_(socket), receiver_(receiver), thread_(), state_(State::kInit)
    {
    }

    /** @brief Destructor, which stops the listener thread. */
    ~Listener()
    {
        stop();
    }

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
     * @tparam TArgs The argument types for the set command function.
     * @param args The arguments for the set command function.
     * @return bool True if the command was scheduled, false if not.
     */
    template<typename... TArgs>
    void scheduleCommand(TArgs&&... args)
    {
        auto state = state_.load(std::memory_order_acquire);
        if (state != State::kRunning)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Trying to schedule a command while not in state kRunning.");
        }
        command_.set(std::forward<TArgs>(args)...);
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
    //             PIPC_LOG_ERROR() << "Listener: Queue error: " << ToString(ret) << std::endl;
    //         }
    //     }
    //     return ret;
    // }

    /**
     * @brief Start listening.
     *
     * @remark
     * Starting an already started listener results in Undefined Behavior.
     */
    void start()
    {
        state_.store(State::kRunning, std::memory_order_relaxed);
        thread_.emplace(&Listener::listen, this);
    }

    /** @brief Stop listening. */
    void stop()
    {
        if (thread_)
        {
            state_.store(State::kStop, std::memory_order_relaxed);
            socket_.notifySelf();
            thread_->join();
            thread_.reset();
            state_.store(State::kInit, std::memory_order_relaxed);
        }
    }

private:
    /**
     * @brief Poll for an input message and call the receiver on it.
     *
     * The message gets popped and checked for validity before using it.
     */
    ReturnCode poll()
    {
        typename Socket::SlotStorage tmp;
        auto ret = socket_.tryReceive(tmp);
        if (EXPECT_LIKELY(ret == ReturnCode::kOk))
        {
            utils::Placeholder* msg = reinterpret_cast<utils::Placeholder*>(&tmp);
            receiver_.receive(socket_, *msg);
        }
        else
        {
            if (ret != ReturnCode::kQueueEmpty)
            {
                PIPC_LOG_ERROR() << "Listener: Queue error: " << ToString(ret) << std::endl;
            }
        }
        return ret;
    }

    /** @brief Listen on the socket until a closed state is recognized. */
    void listen()
    {
        do
        {
            socket_.wait();
            auto state = state_.load(std::memory_order_acquire);
            if (EXPECT_LIKELY(state == State::kRunning))
            {
                auto ret = poll();
                // This should never happen.
                if (ret != ReturnCode::kOk)
                {
                    PIPC_LOG_FATAL() << "Listener: Expected msg, got retval: " << ToString(ret) << std::endl;
                }
            }
            else if (state == State::kCommand)
            {
                // Reset to kRunning before running the command.
                // We have to do this beforehand, as the thread could be halted after executing the command,
                // and a follow-up command or listener stop() would override the state in the meantime.
                state_.store(State::kRunning, std::memory_order_release);
                command_();
            }
            else if (state == State::kStop)
            {
                break;
            }
            else
            {
                PIPC_LOG_FATAL() << "Listener: Unknown state" << std::endl;
            }
        } while (true);
    }

    /** @brief The socket that is listened on. */
    TISocket& socket_;
    /** @brief The message receiver that we forward received messages to. */
    TReceiver& receiver_;
    /** @brief The thread for listening. */
    utils::Optional<std::thread> thread_;
    /** @brief An optional pending command to be executed. */
    utils::Command<void*, void(void*)> command_;
    /** @brief Current state of the listener. */
    std::atomic<State> state_;
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_LISTENER_HPP
