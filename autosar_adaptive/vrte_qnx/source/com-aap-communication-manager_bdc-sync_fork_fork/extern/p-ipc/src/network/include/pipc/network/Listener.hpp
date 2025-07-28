//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_NETWORK_LISTENER_HPP
#define PIPC_NETWORK_LISTENER_HPP

#include "ListenerBase.hpp"
#include "pipc/utils/ErrnoToReturnCode.hpp"

namespace pipc
{
namespace network
{
/**
 * @brief Listener class specialization with thread, extending ListenerBase.
 *
 * @tparam TReceiver The receiving component. Needs to have a receive(Socket&, Msg&) method.
 * @tparam TSocket The PIMP socket type to be used (e.g. with/without E2E protection).
 */
template<typename TReceiver, typename TSocket = Socket>
class Listener final : public ListenerBase<TReceiver, TSocket>
{
private:
    using BaseClass = ListenerBase<TReceiver, TSocket>;

public:
    /** @brief Constructor with references to the socket & receiver. */
    Listener(TSocket& socket, TReceiver& receiver) : BaseClass(socket, receiver)
    {
    }

    /** @brief Destructor, which stops the listener threads. */
    ~Listener()
    {
        stop();
    }

    /** @brief Start listening. */
    // clang-format off
    /* RULECHECKER_comment(2, 18, check_union_object, "Union data type (for pthread_attr_t) is needed, there is no other representation than this one.", true); */
    // clang-format on
    void start()
    {
        this->state_.store(BaseClass::State::kRunning, std::memory_order_release);
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 16384U);
        int result = pthread_create(&thread_, &attr, *this->listen, this);
        if (result == 0)
        {
            threadRunning_ = true;
        }
        else
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix,
                                               "pthread_create in Listener::create",
                                               utils::ErrnoToReturnCode(result));
        }
    }

    /** @brief Stop listening. */
    void stop()
    {
        if (threadRunning_)
        {
            this->state_.store(BaseClass::State::kStop, std::memory_order_release);
            this->socket_.notifySelf();
            int result = pthread_join(thread_, NULL);
            if (result == 0)
            {
                this->state_.store(BaseClass::State::kInit, std::memory_order_release);
                threadRunning_ = false;
            }
            else
            {
                utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix,
                                                   "pthread_join in Listener::stop",
                                                   utils::ErrnoToReturnCode(result));
            }
        }
    }

private:
    /** @brief The thread for listening. */
    pthread_t thread_{};
    /** @brief Flag to mark if the thread is running */
    bool threadRunning_{false};
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_LISTENER_HPP
