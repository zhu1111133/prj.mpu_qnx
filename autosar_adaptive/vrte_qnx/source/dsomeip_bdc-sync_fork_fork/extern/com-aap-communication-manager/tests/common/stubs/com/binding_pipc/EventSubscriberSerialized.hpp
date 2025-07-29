//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP
#define COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP

#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_IProxyEvent.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/IDeserializer.hpp"

namespace com
{
namespace binding_pipc
{
inline namespace stub
{
/** \brief Stub class for EventSubscriberSerialized */
template<size_t N, typename SampleType_T>
class EventSubscriberSerialized : public testing::NiceMock<ara::com::testing::Mock_IProxyEvent<SampleType_T>>
{
public:
    using EventCfgIpc           = com::config::ipc::Event;
    using EventCfgSomeIp        = com::config::someip::Event;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using IDeserializer         = com::serializer::IDeserializer<SampleType_T>;
    using IE2EChecker           = com::e2e::IE2EChecker;

    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /** \brief Constructor for Implicit and IPC deployment. */
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventSubscriberSerialized(const config::DeploymentContext&,
                              const EventCfgT&,
                              UniquePtr<IDeserializer>&&,
                              UniquePtr<IE2EChecker>&&)
    {
    }

    /** \brief Constructor for a "SOME/IP" deployment. */
    EventSubscriberSerialized(const config::DeploymentContext&,
                              const EventCfgSomeIp&,
                              UniquePtr<IDeserializer>&&,
                              UniquePtr<IE2EChecker>&&)

    {
    }
};

} // namespace stub
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP
