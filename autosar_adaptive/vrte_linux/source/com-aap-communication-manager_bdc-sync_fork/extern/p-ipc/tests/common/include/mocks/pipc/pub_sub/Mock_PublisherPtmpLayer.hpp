/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PUB_SUB_MOCK_PUBLISHER_PTMP_LAYER_HPP
#define PIPC_PUB_SUB_MOCK_PUBLISHER_PTMP_LAYER_HPP

#include "pipc/protocol/PtmpEndpoint.hpp"
#include "pipc/pub_sub/PublisherPtmpLayer.hpp"
#include "pipc/utils/Command.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace pub_sub
{
namespace mock
{
class Mock_PublisherPtmpLayer
{
public:
    using HasSubscribersCmd = utils::Command<void*, void(void*, bool)>;

    MOCK_METHOD0(hasSubscribers, bool());
    MOCK_METHOD1(registerHasSubscribersCbk, void(const HasSubscribersCmd&));
    MOCK_METHOD0(unregisterHasSubscribersCbk, void());

    template<typename TEndpoint>
    void startOfferSubscription(TEndpoint&)
    {
        startOfferSubscription_();
    }
    MOCK_METHOD0(startOfferSubscription_, void());

    template<typename TEndpoint>
    void stopOfferSubscription(TEndpoint&)
    {
        stopOfferSubscription_();
    }
    MOCK_METHOD0(stopOfferSubscription_, void());

    template<typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    void sendData(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                  const TMsg& msg,
                  bool isOfferingSubscription)
    {
        sendData_(endpoint, msg, isOfferingSubscription);
    }
    MOCK_METHOD3(sendData_, void(const void*, const void*, bool));
};

} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MOCK_PUBLISHER_PTMP_LAYER_HPP
