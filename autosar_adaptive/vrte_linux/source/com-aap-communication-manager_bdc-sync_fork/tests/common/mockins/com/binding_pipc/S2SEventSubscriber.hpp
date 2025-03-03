//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP
#define COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP

// mocks
#include "mocks/ara/com/Mock_IProxyEvent.hpp"

//
#include "e2e/SamplePtrE2E.hpp"
#include "s2s/s2s_translation.hpp"
#include "s2s/s2s_utils.hpp"
#include "serializer/IS2SDeserializer.hpp"

namespace com
{
namespace binding_pipc
{
template<uint32_t N, typename SampleType>
class S2SEventSubscriber : public ara::com::testing::Mock_IProxyEvent<SampleType>
{
public:
    using EventCfgSomeIp   = com::config::someip::Event;
    using IDeserializer    = com::serializer::IS2SDeserializer<SampleType>;
    using S2SConfig        = com::s2s::S2SEventConfig;
    using SamplePointer    = ara::com::SamplePtr<const SampleType>;
    using SamplePointerE2E = com::e2e::SamplePtrE2E<const SampleType>;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    S2SEventSubscriber(const config::someip::DeploymentContext&,
                       const EventCfgSomeIp&,
                       UniquePtr<IDeserializer>&&,
                       S2SConfig&&,
                       std::vector<com::s2s::S2SE2ECheckerConfig>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP
