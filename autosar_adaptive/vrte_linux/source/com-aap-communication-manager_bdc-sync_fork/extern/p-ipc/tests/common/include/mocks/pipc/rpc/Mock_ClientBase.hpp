/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
    using ServerAvailabilityCmd = utils::Command<void*, void(void*, bool)>;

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
