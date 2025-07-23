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

#ifndef PIPC_SESSION_PROVIDERPTP_LAYER_HPP
#define PIPC_SESSION_PROVIDERPTP_LAYER_HPP

#include "SessionId.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

namespace pipc
{
namespace session
{
/**
 * @brief A Service Provider for a 1-to-1 connection to a User.
 *
 * Encapsulates session handling. This layer merely contains the
 * sessionId set by the Provider, so it can be inserted when sending
 * messages.
 */
class ProviderPtpLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(Header other) const
        {
            return (sessionId == other.sessionId);
        }

        /** @brief Session ID (255 is reserved for session layer messages). */
        SessionId sessionId{};
    };

    /** @brief Default constructor. */
    ProviderPtpLayer() : protocol::DefaultLayer(), sessionId_(NO_SESSION_ID)
    {
    }

    /** @brief Initialize this layer. */
    void init(SessionId sessionId)
    {
        sessionId_ = sessionId;
    }

    // Put this layer's header into place
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void prepare(Header& header) const
    {
        header.sessionId = sessionId_;
    }

private:
    /**
     * @brief Id of the session, if a connection has been established.
     *
     * @todo
     * Do we need sessionId here? Probably not, as it's the same as EndpointId.
     */
    SessionId sessionId_;
};

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_PROVIDERPTP_LAYER_HPP
