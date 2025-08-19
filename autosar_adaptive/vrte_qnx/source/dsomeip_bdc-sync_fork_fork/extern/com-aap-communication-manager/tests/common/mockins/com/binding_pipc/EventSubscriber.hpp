//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP
#define COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP

#include "config/Service.hpp"
#include "mocks/ara/com/Mock_IProxyEvent.hpp"

#include <atomic>

namespace com
{
namespace binding_pipc
{
template<typename SampleType>
class EventSubscriber : public ara::com::testing::Mock_IProxyEvent<SampleType>
{
public:
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventSubscriber(const config::DeploymentContext& context, const EventCfgT& eventCfg)
    {
    }
};

} // namespace binding_pipc
} // namespace com
#endif // COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP
