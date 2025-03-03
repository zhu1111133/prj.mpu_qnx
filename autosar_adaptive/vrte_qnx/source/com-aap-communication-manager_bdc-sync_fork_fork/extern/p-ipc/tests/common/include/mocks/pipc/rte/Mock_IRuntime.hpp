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

#ifndef PIPC_RTE_MOCK_MOCK_IRUNTIME_HPP
#define PIPC_RTE_MOCK_MOCK_IRUNTIME_HPP

#include "pipc/rte/IRuntime.hpp"

#include "gmock/gmock.h"

namespace pipc
{
namespace rte
{
namespace mock
{
/** @brief Mock of the IRuntime interface. */
class Mock_IRuntime : public IRuntime
{
public:
    MOCK_METHOD0(getDispatcher, MsgDispatcher&());

    MOCK_METHOD1(registerProvider, ReturnCode(IApp&));

    MOCK_METHOD1(registerUser, ReturnCode(IApp&));

    MOCK_METHOD1(startOffer, void(IApp&));

    MOCK_METHOD1(stopOffer, void(IApp&));

    MOCK_METHOD1(unregisterProvider, void(IApp&));

    MOCK_METHOD1(unregisterUser, void(IApp&));

    MOCK_CONST_METHOD0(getNodeId, network::NodeId());
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_MOCK_IRUNTIME_HPP
