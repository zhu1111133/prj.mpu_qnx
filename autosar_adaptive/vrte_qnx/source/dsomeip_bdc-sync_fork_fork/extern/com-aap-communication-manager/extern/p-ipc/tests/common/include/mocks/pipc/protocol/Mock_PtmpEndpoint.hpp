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

#ifndef PIPC_PROTOCOL_TESTING_MOCK_PTMP_ENDPOINT_HPP
#define PIPC_PROTOCOL_TESTING_MOCK_PTMP_ENDPOINT_HPP

#include "Mock_PtpEndpoint.hpp"
#include "pipc/protocol/EndpointId.hpp"
#include "pipc/protocol/EndpointEntry.hpp"

#include <atomic>

namespace pipc
{
namespace protocol
{
namespace mock
{
/** @brief Mock of a PtmpEndpoint with one layer for testing. */
template<size_t NEndpoints,
         typename TNetworkLayer,
         typename TTransportLayer,
         typename TSessionLayer,
         typename TAppLayer,
         typename TNetworkPtmpLayer,
         typename TTransportPtmpLayer,
         typename TSessionPtmpLayer,
         typename TAppPtmpLayer>
class Mock_PtmpEndpoint : public Mock_EndpointBase<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>
{
public:
    using PtpEndpoint = Mock_PtpEndpoint<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;
    using PtpEndpointEntry = EndpointEntry<PtpEndpoint>;

    MOCK_METHOD1_T(get, PtpEndpoint*(EndpointId));
    MOCK_METHOD1_T(idx, EndpointId(const PtpEndpoint&));
    MOCK_METHOD1_T(allocate, PtpEndpoint*(EndpointId&));
    MOCK_METHOD1(invalidate, void(EndpointId));
    MOCK_METHOD2_T(find_, PtpEndpoint*(PtpEndpoint&, EndpointId&));
    template<size_t NLayer>
    constexpr PtpEndpoint* find(PtpEndpoint& endpoint, EndpointId& idx) noexcept
    {
        return find_(endpoint, idx);
    }

    MOCK_METHOD0(receive_, ReturnCode());
    template<typename TMsg, typename... TArgs>
    inline ReturnCode receive(TMsg&, TArgs&&...)
    {
        return receive_();
    }

    MOCK_METHOD0_T(getEndpointEntries, std::array<PtpEndpointEntry, NEndpoints>&());
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_TESTING_MOCK_PTMP_ENDPOINT_HPP
