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

#ifndef PIPC_SD_PROCCONNECTIONLISTENER_HPP
#define PIPC_SD_PROCCONNECTIONLISTENER_HPP

#include "pipc/network/ListenerBase.hpp"

#include <mutex>
#include <thread>

using namespace pipc::network;

namespace pipc
{
namespace sd
{
/**
 * @brief Listener class specialization used in ProcConnectionEntry.
 *
 * @tparam TReceiver The receiving component. Needs to have a receive(Socket&, Msg&) method.
 * @tparam TSocket The PIMP socket type to be used (e.g. with/without E2E protection).
 */
// clang-format off
template<typename TReceiver, typename TSocket = Socket>
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] Inheriting constructor is used
class ProcConnectionListener final : public ListenerBase<TReceiver, TSocket>
// clang-format on
{
private:
    using BaseClass = ListenerBase<TReceiver, TSocket>;

public:
    /** @brief Constructor with references to the socket & receiver. */
    ProcConnectionListener(TSocket& socket, TReceiver& receiver) : BaseClass(socket, receiver)
    {
    }

    /** @brief Destructor, which stops the listener thread. */
    ~ProcConnectionListener()
    {
        stop();
    }

    /**
     * @brief Init the listener.
     */
    void init()
    {
        this->state_.store(BaseClass::State::kRunning, std::memory_order_relaxed);
    }

    /** @brief Stop the listener. */
    void stop()
    {
        if (this->state_ == BaseClass::State::kRunning)
        {
            this->state_.store(BaseClass::State::kStop, std::memory_order_relaxed);
            this->socket_.notifySelf();
        }
    }

    /** @brief  Callback to the listener function from the base class.
     *
     *  This callback is provided to the listener thread.
     */
    static void Listen(ProcConnectionListener& obj)
    {
        BaseClass::listen(&obj);
    }
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_PROCCONNECTIONLISTENER_HPP
