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

#ifndef PIPC_RPC_MOCK_CLIENTBASE_HPP
#define PIPC_RPC_MOCK_CLIENTBASE_HPP

#include "mocks/pipc/rte/Mock_User.hpp"
#include "pipc/utils/Command.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
class Mock_ClientBase : public rte::mock::Mock_User<>
{
public:
    using ServerAvailabilityCmd = utils::Command<void(utils::Placeholder&, bool)>;

    Mock_ClientBase()
    {
        EXPECT_CALL(*this, registerServerAvailabilityCbk).Times(testing::AnyNumber());
    }

    MOCK_METHOD1_T(registerServerAvailabilityCbk, void(const ServerAvailabilityCmd&));
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_CLIENTBASE_HPP
