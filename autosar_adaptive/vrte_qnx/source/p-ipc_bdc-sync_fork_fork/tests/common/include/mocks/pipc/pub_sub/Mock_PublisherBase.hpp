//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    using HasSubscribersCmd = utils::Command<void(utils::Placeholder&, bool)>;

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
