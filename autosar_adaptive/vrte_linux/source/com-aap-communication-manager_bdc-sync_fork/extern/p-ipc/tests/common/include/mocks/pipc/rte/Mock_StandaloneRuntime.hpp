/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RTE_MOCK_STANDALONERUNTIME_HPP
#define PIPC_RTE_MOCK_STANDALONERUNTIME_HPP

#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/network/NodeId.hpp"

#include "gmock/gmock.h"

namespace pipc
{
namespace rte
{
namespace mock
{
/** @brief Mock of the StandaloneRuntime interface. */
class Mock_StandaloneRuntime : public rte::mock::Mock_IRuntime
{
public:
    Mock_StandaloneRuntime(network::NodeId)
    {
    }
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_STANDALONERUNTIME_HPP
