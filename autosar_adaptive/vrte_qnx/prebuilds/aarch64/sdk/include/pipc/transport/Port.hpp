//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TRANSPORT_PORT_HPP
#define PIPC_TRANSPORT_PORT_HPP

#include <cstdint>

namespace pipc
{
namespace transport
{
/**
 * @brief Definition of a port.
 *
 * The port is merely an integer, which is used to route a message to a destination.
 * The purpose of this port is similar to how ports are utilized in network protocols.
 */
using Port                         = uint16_t;
static constexpr Port INVALID_PORT = 0x7FFFU;

/** @brief Convert a logical port to the internal representation. */
constexpr Port MakePort(Port port)
{
    if (port <= INVALID_PORT)
    {
        return static_cast<Port>(port * 2U);
    }
    else
    {
        return static_cast<Port>(INVALID_PORT * 2U);
    }
}

/** @brief Convert an internal port to the logical presentation. */
constexpr Port GetPort(Port port)
{
    return static_cast<Port>(port / 2U);
}

/**
 * @brief PortPair used for endpoint communication
 */
struct PortPair
{
    Port ctrlPort{};
    Port dataPort{};

    /** @brief Equal operator. */
    inline bool operator==(PortPair other) const
    {
        bool same = ((ctrlPort == other.ctrlPort) && (dataPort == other.dataPort));
        return same;
    }
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_PORT_HPP
