/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#ifndef PIPC_TRANSPORT_RUNTIME_HPP
#define PIPC_TRANSPORT_RUNTIME_HPP

#include "mockins/pipc/transport/MsgDispatcher.hpp"

namespace pipc
{
namespace transport
{
inline namespace agent
{
/**
 * @brief Agent for the transport's Runtime.
 *
 * The agent uses a re-compilation of transport::Runtime combined with
 * a mock-in of transport::MsgDispatcher. The re-compilation is required
 * for tests, otherwise the used singleton has been built against the real
 * MsgDispatcher and this conflicts with the mocked-in MsgDispatcher one.
 */
class Runtime
{
private:
    Runtime()
    {
    }

public:
    static MsgDispatcher& GetDispatcher()
    {
        static MsgDispatcher instance;
        return instance;
    }
};

} // namespace agent
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_RUNTIME_HPP
