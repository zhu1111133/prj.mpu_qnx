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

#ifndef PIPC_NETWORK_PTPLAYER_HPP
#define PIPC_NETWORK_PTPLAYER_HPP

#include "Socket.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Protocol.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace network
{
/**
 * @brief Network PTP layer.
 *
 * Encapsulates the socket we want to send to.
 * The network layer is the lowest layer we have, it also needs to provide
 * a send method.
 */
class PtpLayer : public protocol::DefaultLayer
{
public:
    /** @brief Equal operator. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    inline bool operator==(PtpLayer other) const
    {
        return socket_ == other.socket_;
    }

    /** @brief Retrieve the current socket. */
    Socket* getSocket() const
    {
        return socket_;
    }

    /** @brief Send a message. */
    /* RULECHECKER_comment(1, 2, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    template<typename T>
    ReturnCode send(const T& msg)
    {
        auto ret = socket_->trySend(msg);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // Dropped PDUs are not handled, thus printing a FATAL log msg
            PIPC_LOG_ERROR() << "network::PtpLayer: Error sending to node " << static_cast<size_t>(socket_->getNodeId())
                             << ", ReturnCode " << ToString(ret);
            return ReturnCode::kNetworkError;
        }
        return ReturnCode::kOk;
    }

    /** @brief Initialize the socket. */
    void init(Socket& socket)
    {
        socket_ = &socket;
    }

    /**
     * @brief Receive a message.
     */
    // clang-format off
    // RULECHECKER_comment(3, 2, check_max_parameters, "Function receive of class LoanClientUntyped exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
    template<size_t NLayer, typename TMsg, typename T0, typename T1, typename T2, typename T3, typename... TArgs>
    inline ReturnCode receive(PtpEndpoint<T0, T1, T2, T3>& endpoint, TMsg& msg, Socket& socket, TArgs&&... args)
    {
        // Fast path: Assume the socket is as expected; consume it and pass on.
        if (&socket == socket_)
        {
            return protocol::Forward<NLayer>(endpoint, msg, std::forward<TArgs>(args)...);
        }
        else
        {
            return ReturnCode::kNetworkError;
        }
    }

private:
    /** @brief Pointer to the socket, where messages get sent through. */
    Socket* socket_{};
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_PTPLAYER_HPP
