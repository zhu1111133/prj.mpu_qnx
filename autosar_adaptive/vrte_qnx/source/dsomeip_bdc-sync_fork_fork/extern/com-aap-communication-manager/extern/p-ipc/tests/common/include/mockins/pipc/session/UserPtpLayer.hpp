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

#ifndef PIPC_SESSION_USERPTPLAYER_HPP
#define PIPC_SESSION_USERPTPLAYER_HPP

#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace session
{
inline namespace mockin
{
class UserPtpLayer : public protocol::mock::Mock_DefaultLayer
{
public:
    MOCK_METHOD2(init, void(ProviderId, protocol::LayerState));

    template<size_t NLayer, typename TEndpoint, typename... TLayers>
    void destroy(TEndpoint&)
    {
        destroy();
    }
    MOCK_METHOD0(destroy, void());
};
} // namespace mockin

using UserPtpLayer = mockin::UserPtpLayer;

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_USERPTPLAYER_HPP
