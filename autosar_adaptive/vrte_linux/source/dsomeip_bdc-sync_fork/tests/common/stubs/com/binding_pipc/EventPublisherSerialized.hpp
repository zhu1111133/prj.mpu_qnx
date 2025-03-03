//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP

#include "config/IServiceIntfCfg.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ISerializer.hpp"

namespace com
{
namespace binding_pipc
{
/** \brief Stub class for EventPublisherSerialized */
template<size_t N, typename SampleType_T>
class EventPublisherSerialized : public testing::NiceMock<ara::com::testing::Mock_ISkeletonEvent<SampleType_T>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc        = ara::com::ComErrc;
    using EventCfgIpc    = com::config::EventCfgIpc;
    using EventCfgSomeIp = com::config::EventCfgSomeIp;
    using IE2EProtector  = e2e::IE2EProtector;
    using ISerializer    = com::serializer::ISerializer<SampleType_T>;
    using SampleType     = SampleType_T;
    template<typename T>
    using UniquePtr      = ara::com::UniquePtr<T>;

    /** \brief Constructor for an IPC deployment */
    EventPublisherSerialized(const config::DeploymentContextIpc&,
                             const EventCfgIpc&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<IE2EProtector>&&)
    {
    }

    /** \brief Constructor for a "SOME/IP" deployment */
    EventPublisherSerialized(const config::DeploymentContextSomeIp&,
                             const EventCfgSomeIp&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<IE2EProtector>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
