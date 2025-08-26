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

#ifndef PIPC_DAEMON_MOCK_SDSOCKET_HPP
#define PIPC_DAEMON_MOCK_SDSOCKET_HPP

#include "mocks/pipc/network/Mock_TISocket.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace daemon
{
// forward declarations
namespace mock
{
struct Mock_ProcEntry;
}
using ProcEntry = mock::Mock_ProcEntry;

namespace mock
{
class Mock_SdSocket : public pipc::network::mock::Mock_TISocket
{
public:
    MOCK_METHOD1(create, ReturnCode(network::NodeId nodeId));
    MOCK_METHOD1(connect, ReturnCode(network::NodeId nodeId));

    const ProcEntry& getProcEntry() const
    {
        return *procEntry_;
    }
    void setProcEntry(const ProcEntry& procEntry)
    {
        procEntry_ = &procEntry;
    }

private:
    /** @brief The related ProcEntry. */
    const ProcEntry* procEntry_{};
};
} // namespace mock
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_SDSOCKET_HPP
