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

#ifndef PIPC_SD_MOCK_SDSOCKET_HPP
#define PIPC_SD_MOCK_SDSOCKET_HPP

#include "mockins/pipc/network/Socket.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace sd
{
namespace mock
{
class Mock_SdSocket : public network::Socket
{
public:
    MOCK_METHOD1(create, ReturnCode(network::NodeId nodeId));
    MOCK_METHOD1(connect, ReturnCode(network::NodeId nodeId));
};
} // namespace mock
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_MOCK_SDSOCKET_HPP
