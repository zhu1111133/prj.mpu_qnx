#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "triggeroutosmstateskeletonimpl.hpp"

namespace stm
{
using evt::OsmState;
namespace eh
{
static ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_POWERSTATE = "1";

static std::map<OsmState, ara::sm::PowerStateType> m_mapPowerStateEventsToState =
{
    {OsmState::OSM_STATE_PREPARE_SHUTDOWN,              ara::sm::PowerStateType::kPowerStatePrepareShutdownEntered},
    {OsmState::OSM_STATE_PREPARE_SHUTDOWN_LEGACY,       ara::sm::PowerStateType::kPowerStatePrepareShutdownReached},
};


CTriggerOutPowerStateImpl::CTriggerOutPowerStateImpl(msg_loop::EventId event_id)
: _event_helper(event_id)
, m_skelTriggerOutPowerState(ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_POWERSTATE),
    ara::com::MethodCallProcessingMode::kEventSingleThread)
, _current_power_state(ara::sm::PowerStateType::kPowerStateInit)
{
    setDefault();

    auto res = m_skelTriggerOutPowerState.Notifier.RegisterGetHandler([this]() -> ara::core::Future<ara::sm::PowerStateType>
    { 
        return this->handleGet(); 
    }); // PRQA S 2442

    if (res.HasValue() == false) {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    _event_helper.RegisterEventCallback(
        MsgId::kOsmState,
        std::bind(&CTriggerOutPowerStateImpl::handlePowerStateMsg, this, std::placeholders::_1));

    _event_helper.Start();

    res = m_skelTriggerOutPowerState.OfferService();
    if (res)  {
        LOG_DEBUG << "Trigger Out Power State offer service successfully";
    } else {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "Trigger Out Power State offer service failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

void CTriggerOutPowerStateImpl::Stop()
{
    LOG_DEBUG;
    m_skelTriggerOutPowerState.StopOfferService();
    _event_helper.Stop();
}

void CTriggerOutPowerStateImpl::handlePowerStateMsg(Message& msg)
{
    //LOG_DEBUG;
    auto &osm_state_msg = static_cast<evt::OsmStateMsg&>(msg);    /*PRQA S 3076*/
    const evt::OsmState osm_state = osm_state_msg.getOsmState();
    // Search the received event in m_mapPowerStateEventsToState map
    const auto& iter = m_mapPowerStateEventsToState.find(osm_state);
    if (m_mapPowerStateEventsToState.end() != iter) {
        const ara::sm::PowerStateType power_state = iter->second;
        {
            const std::lock_guard<std::mutex> lock{_osm_state_mutex};
            _current_power_state = power_state;
        }        
        const auto res = m_skelTriggerOutPowerState.Notifier.Update(power_state);
        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "Update Power state failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
}

ara::core::Future<ara::sm::PowerStateType> CTriggerOutPowerStateImpl::handleGet() const
{
    ara::sm::PowerStateType power_state{};
    {
        const std::lock_guard<std::mutex> lock{_osm_state_mutex};
        power_state = _current_power_state;
    }
    ara::core::Promise<ara::sm::PowerStateType> currOsmState;
    currOsmState.set_value(power_state);

    return currOsmState.get_future();
}

void CTriggerOutPowerStateImpl::setDefault()
{
    constexpr ara::sm::PowerStateType power_state = ara::sm::PowerStateType::kPowerStateInit;

    // Assign default values at the field before offering the service, this is required due to change in the com
    // framework. Without the update, the application will crash because it won't have a value in the field
    const auto res = m_skelTriggerOutPowerState.Notifier.Update(power_state);
    if ((!res.HasValue()) && (res.Error() != ara::com::ComErrc::kServiceNotOffered))
    {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "setDefault failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

}  // namespace eh
}  // namespace stm

