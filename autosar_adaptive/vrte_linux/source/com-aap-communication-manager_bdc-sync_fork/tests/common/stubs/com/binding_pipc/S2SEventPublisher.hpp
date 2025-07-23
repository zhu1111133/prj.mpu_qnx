#ifndef COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP
#define COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP

#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "s2s/s2s_translation.hpp"
#include "s2s/s2s_types.hpp"
#include "s2s/s2s_utils.hpp"
#include "serializer/IS2SSerializer.hpp"

namespace com
{
namespace binding_pipc
{
/** @brief Class for publishing and sending S2S events on Pipc.
 *  Allows configuration of E2E protection
 *  Allows configuration of s2s Serialization
 *  Allows configuration of s2s Config
 */
template<size_t N, typename SampleType>
class S2SEventPublisher : public testing::NiceMock<ara::com::testing::Mock_ISkeletonEvent<SampleType>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc               = ara::com::ComErrc;
    using EventCfgSomeIp        = com::config::someip::Event;
    using S2SEventConfig        = com::s2s::S2SEventConfig;
    using S2SE2EProtectorConfig = s2s::S2SE2EProtectorConfig;
    using S2SSerializer         = com::serializer::IS2SSerializer<SampleType>;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /** \brief Constructor for a "SOME/IP" deployment */
    S2SEventPublisher(const config::someip::DeploymentContext&,
                      const EventCfgSomeIp&,
                      const S2SEventConfig&,
                      UniquePtr<S2SSerializer>&&,
                      std::vector<com::s2s::S2SE2EProtectorConfig>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP
