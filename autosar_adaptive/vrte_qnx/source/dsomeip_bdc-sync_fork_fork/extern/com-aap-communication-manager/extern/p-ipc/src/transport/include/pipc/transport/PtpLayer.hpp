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

#ifndef PIPC_TRANSPORT_PTPLAYER_HPP
#define PIPC_TRANSPORT_PTPLAYER_HPP

#include "Port.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

namespace pipc
{
namespace transport
{
/**
 * @brief Transport layer.
 *
 * Encapsulates source and destination port, maybe a seq. no. later.
 */
class PtpLayer : public protocol::DefaultLayer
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

    /** @brief Reduced header for datagram messages. */
    struct DataHeader
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(DataHeader other) const
        {
            return (dstPort == other.dstPort);
        }

        Port dstPort{};
    };

    /** @brief Equal operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    inline bool operator==(PtpLayer other) const
    {
        return (dstPort_ == other.dstPort_) && (srcPort_ == other.srcPort_);
    }

    /** @brief Put this layer's header into place. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void prepare(Header& header) const
    {
        // PIPC_LOG_DEBUG() << "Transport (ctrl): Inserting header (dst|src " << getDstPort() << "|" << getSrcPort() << ")"
        //           ;
        header.dstPort = dstPort_;
        header.srcPort = srcPort_;
    }

    /** @brief Put a datagram header into place. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void prepare(DataHeader& header) const
    {
        // PIPC_LOG_DEBUG() << "Transport (data): Inserting header (dst " << getDstPort() << ")" ;
        header.dstPort = dstPort_ | 1U;
    }

    /** @brief Initialize this layer. */
    void init(Port dstPort)
    {
        setDstPort(dstPort);
    }

    /** @brief Initialize this layer. */
    void init(Port dstPort, Port srcPort)
    {
        setDstPort(dstPort);
        setSrcPort(srcPort);
    }

    inline Port getDstPort() const
    {
        return GetPort(dstPort_);
    }

    inline Port getSrcPort() const
    {
        return GetPort(srcPort_);
    }

    inline void setDstPort(Port port)
    {
        dstPort_ = MakePort(port);
    }

    inline void setSrcPort(Port port)
    {
        srcPort_ = MakePort(port);
    }
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
    template<size_t NLayer, typename... TLayers>
    inline ReturnCode receive(PtpEndpoint<TLayers...>& endpoint, Message<PayloadRx, NLayer, TLayers...>& pdu)
    {
        // PIPC_LOG_DEBUG() << "Got message from port: " << GetPort(pdu.header().srcPort) ;
        // HINT: We don't need to check for the the header's dstPort, we wouldn't be
        // receiving the message if it was wrong
        if (pdu.header().srcPort == dstPort_)
        {
            return protocol::Forward<NLayer>(endpoint, pdu);
        }
        else
        {
            return ReturnCode::kTransportError;
        }
    }

private:
    /** @brief The internal port to send messages to. */
    Port dstPort_{MakePort(INVALID_PORT)};
    /** @brief The internal port to receive messages from. */
    Port srcPort_{MakePort(INVALID_PORT)};
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_PTPLAYER_HPP
