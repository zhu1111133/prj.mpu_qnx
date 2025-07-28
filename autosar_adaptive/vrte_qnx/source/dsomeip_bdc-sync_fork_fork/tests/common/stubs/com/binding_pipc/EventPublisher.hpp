//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_HPP

#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "serializer/ISerializer.hpp"
#include "config/IServiceIntfCfg.hpp"
#include "pipc/session/ProviderId.hpp"

namespace com
{
namespace binding_pipc
{
/** \brief Stub class for EventPublisher */
template<typename SampleType_T>
class EventPublisher : public testing::NiceMock<ara::com::testing::Mock_ISkeletonEvent<SampleType_T>>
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
    using PipcProviderId = pipc::session::ProviderId;

    /** \brief Constructor for an IPC deployment */
    EventPublisher(const config::DeploymentContextIpc&, const EventCfgIpc&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_HPP
