/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RTE_STANDALONERUNTIME_HPP
#define PIPC_RTE_STANDALONERUNTIME_HPP

#include "mocks/pipc/rte/Mock_StandaloneRuntime.hpp"

namespace pipc
{
namespace rte
{
class StandaloneRuntime : public mock::Mock_StandaloneRuntime
{
public:
    using BaseClass = mock::Mock_StandaloneRuntime;
    using BaseClass::BaseClass;

    static StandaloneRuntime& GetInstance(network::NodeId nodeId = 0)
    {
        static StandaloneRuntime runtime(nodeId);
        return runtime;
    }
};

// using StandaloneRuntime = mock::Mock_StandaloneRuntime;

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_STANDALONERUNTIME_HPP
