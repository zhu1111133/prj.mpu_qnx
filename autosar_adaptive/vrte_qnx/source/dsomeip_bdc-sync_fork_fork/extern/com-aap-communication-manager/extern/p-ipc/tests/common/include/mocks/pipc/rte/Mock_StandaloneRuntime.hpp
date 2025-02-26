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
