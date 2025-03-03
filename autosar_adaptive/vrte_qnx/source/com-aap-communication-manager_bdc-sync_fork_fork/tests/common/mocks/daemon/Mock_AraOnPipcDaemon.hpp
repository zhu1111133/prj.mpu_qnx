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

#ifndef DAEMON_MOCK_ARA_ON_PIPC_DAEMON_HPP
#define DAEMON_MOCK_ARA_ON_PIPC_DAEMON_HPP

#include "mockins/pipc/daemon/DaemonBase.hpp"

#include <gmock/gmock.h>

namespace com
{
namespace daemon
{
namespace mock
{
class Mock_AraOnPipcDaemon final : public pipc::daemon::DaemonBase
{
    using Base = pipc::daemon::DaemonBase;

public:
    using Base::Base;

    Mock_AraOnPipcDaemon(std::shared_ptr<iam::Iam>)
    {
    }

    MOCK_METHOD0(construct, void());
};
} // namespace mock
} // namespace daemon
} // namespace com
#endif // DAEMON_MOCK_ARA_ON_PIPC_DAEMON_HPP
