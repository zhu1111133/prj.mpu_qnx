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
