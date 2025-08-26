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

#ifndef PIPC_DAEMON_MOCK_DAEMON_HPP
#define PIPC_DAEMON_MOCK_DAEMON_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace daemon
{
namespace mock
{
class Mock_Daemon
{
public:
    MOCK_METHOD(void, start, ());
    MOCK_METHOD(void, stop, ());
};
} // namespace mock

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_DAEMON_HPP
