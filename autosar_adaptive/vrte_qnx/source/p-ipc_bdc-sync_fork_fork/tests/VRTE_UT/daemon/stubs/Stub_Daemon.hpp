//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_STUB_DAEMON_HPP
#define PIPC_DAEMON_STUB_DAEMON_HPP

#include "mockins/pipc/daemon/Daemon.hpp"

#include <memory>

namespace pipc
{
namespace daemon
{
class StubDaemon
{
public:
    mockin::Daemon mockDaemon;
    StubDaemon()
    {
        EXPECT_CALL(mockDaemon, start).Times(2).WillOnce(testing::Return()).WillOnce(testing::Throw(1));
        EXPECT_CALL(mockDaemon, stop).Times(1);
    }

    void start()
    {
        mockDaemon.start();
    }

    void stop()
    {
        mockDaemon.stop();
    }
};
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_STUB_DAEMON_HPP
