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

#ifndef PIPC_TRANSPORT_RUNTIME_HPP
#define PIPC_TRANSPORT_RUNTIME_HPP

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
