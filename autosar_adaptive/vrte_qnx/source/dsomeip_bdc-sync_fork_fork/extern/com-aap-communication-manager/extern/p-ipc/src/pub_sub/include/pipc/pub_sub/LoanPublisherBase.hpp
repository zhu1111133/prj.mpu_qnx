//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_LOAN_PUBLISHERBASE_HPP
#define PIPC_PUB_SUB_LOAN_PUBLISHERBASE_HPP

#include "LoanPublisherPtmpLayer.hpp"
#include "PublisherBase.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace pub_sub
{
namespace internal
{
/**
 * @brief LoanPublisherBase for type-independent parts of Publisher.
 *
 * @tparam PtmpLayer The type of the Ptmp layer' object.
 * @remark
 * The base class is carefully designed to minimize code duplication and
 * optimize branch prediction:
 * The ReceiveRestitution callback with the subscription logic is the same for
 * all publishers, meaning the same function will be registered at the
 * MsgDispatcher.
 */
template<size_t NSubscribers = PIPC_MAX_USERS_PER_PROVIDER, typename PtmpLayer = void, typename PtpLayer = void>
class LoanPublisherBase : public internal::PublisherBase<NSubscribers, PtmpLayer, PtpLayer>
{
protected:
    using BaseClass    = internal::PublisherBase<NSubscribers, PtmpLayer, PtpLayer>;
    using RestituteMsg = loan::RestituteMsg;
    using Socket       = network::Socket;

public:
    using Mutex = typename BaseClass::Mutex;

    /**
     * @brief Do a registration at the runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doRegistration()
    {
        auto callbackReceiveRestitution
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveRestitution), &ReceiveRestitution>(*this);
        BaseClass::doRegistration(callbackReceiveRestitution);
    }

protected:
    using BaseClass::BaseClass;

    /**
     * @brief Wrapper to receive a restitution message.
     */
    static void ReceiveRestitution(LoanPublisherBase& obj, Socket& socket, transport::Datagram<RestituteMsg>& msg)
    {
        obj.receiveRestitution(socket, msg);
    }

    /**
     * @brief Function for receiving a restitution.
     */
    inline void receiveRestitution(Socket& socket, transport::Datagram<RestituteMsg>& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        auto idx        = msg.payload().getDebitorId();
        auto subscriber = this->endpoint_.get(idx);
        // Assert that the sender exists
        if (EXPECT_UNLIKELY(!subscriber))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanPublisherBase: Received restitution with invalid session id." ;
            // clang-format on
            return;
        }
        // Assert for the correct identity of the sender
        if (EXPECT_UNLIKELY(subscriber->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanPublisherBase: Received restitution with invalid identity." ;
            // clang-format on
            return;
        }
        // Assert the loan Id is correct
        // HINT:
        // Invalid restitutions could occur in rare cases:
        // - Some app goes rogue and sends garbage to the publisher
        if (EXPECT_UNLIKELY(this->getAppLayer().restitute(msg.payload()) != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "LoanPublisherBase: Received invalid loan id." ;
            // clang-format on
            return;
        }
        subscriber->template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().decrementCurrentSampleCount();
    }
};

} // namespace internal

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOAN_PUBLISHERBASE_HPP
