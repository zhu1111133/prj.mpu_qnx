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

#ifndef PIPC_TRANSPORT_MESSAGE_HPP
#define PIPC_TRANSPORT_MESSAGE_HPP

#include "PtpLayer.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/utils/Tuple.hpp"

namespace pipc
{
namespace transport
{
/** @brief Definition of a Message on the transport layer. */
template<typename T>
using Message
    = protocol::Message<T, static_cast<size_t>(protocol::LayerType::kTransport), network::PtpLayer, transport::PtpLayer>;

/** @brief Definition of a Datagram, containing only a dst port and a payload. */
template<typename T>
class Datagram
{
public:
    /** @brief Default constructor. */
    constexpr Datagram()
    {
    }

    /** @brief Get the header of the datagram (transport layer). */
    transport::PtpLayer::DataHeader& header() const
    {
        return data_.template get<static_cast<size_t>(protocol::LayerType::kTransport)>();
    }

    /** @brief Get the payload of the datagram. */
    T& payload() const
    {
        return data_.template get<static_cast<int>(protocol::LayerType::kTransport) + 1>();
    }

    /** @brief Equal operator (used mainly for testing). */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline bool operator==(const Datagram& other) const
    {
        return data_ == other.data_;
    }

private:
    alignas(8) utils::Tuple<network::PtpLayer::Header, transport::PtpLayer::DataHeader, T> data_{};
};

} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_MESSAGE_HPP
