//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TRANSPORT_PTMPLAYER_HPP
#define PIPC_TRANSPORT_PTMPLAYER_HPP

#include "Port.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

namespace pipc
{
namespace transport
{
/**
 * @brief PTMP Layer on the transport level.
 *
 * Similar to the PtpLayer, but expects incoming messages
 * from different ports and therefore doesn't contain a dstPort.
 */
class PtmpLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(Header other) const
        {
            return (dstPort == other.dstPort) && (srcPort == other.srcPort);
        }

        Port dstPort{};
        Port srcPort{};
    };

    /** @brief Initialize this layer. */
    void init(Port srcPort)
    {
        setSrcPort(srcPort);
    }

    inline Port getSrcPort() const
    {
        return GetPort(srcPort_);
    }

    inline void setSrcPort(Port port)
    {
        srcPort_ = MakePort(port);
    }

private:
    /** @brief The internal port to receive messages from. */
    Port srcPort_{MakePort(INVALID_PORT)};
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_PTMPLAYER_HPP
