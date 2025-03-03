/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PUB_SUB_MOCK_PUBLISHERBASE_HPP
#define PIPC_PUB_SUB_MOCK_PUBLISHERBASE_HPP

#include "mocks/pipc/rte/Mock_Provider.hpp"
#include "pipc/utils/Command.hpp"

namespace pipc
{
namespace pub_sub
{
namespace mock
{
class Mock_PublisherBase : public rte::mock::Mock_Provider<>
{
public:
    using HasSubscribersCmd = utils::Command<void*, void(void*, bool)>;

    MOCK_METHOD0(hasSubscribers, bool());
    MOCK_METHOD1(registerHasSubscribersCbk, void(const HasSubscribersCmd&));
    MOCK_METHOD0(unregisterHasSubscribersCbk, void());

    MOCK_METHOD0(startOfferSubscription, void());
    MOCK_METHOD1(startOfferSubscription, void(utils::NoLock));
    MOCK_METHOD0(stopOfferSubscription, void());
    MOCK_METHOD1(stopOfferSubscription, void(utils::NoLock));
};
} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MOCK_PUBLISHERBASE_HPP
