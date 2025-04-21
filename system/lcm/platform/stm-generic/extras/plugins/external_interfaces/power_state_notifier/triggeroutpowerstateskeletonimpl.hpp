#ifndef TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED
#define TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED
#include <cstdint>
#include <map>
#include <string>
#include <mutex>

#include "ara/core/string_view.h"
#include "ara/sm/triggerout_power_state_skeleton.h"
#include "EventHelper.hpp"
#include "evt/message_osm.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace eh
{

extern ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_POWERSTATE;

/// @brief: Implementation of TriggerOut_OsmState service interface.
///         This interface is used to notify the OSM States via an
///         ara::com service interface (TriggerOut_OsmState)
class CTriggerOutPowerStateImpl
{
public:
    /// @brief: Constructor
    explicit CTriggerOutPowerStateImpl(msg_loop::EventId event_id);
    /// @brief: Destructor
    ~CTriggerOutPowerStateImpl() noexcept
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void Stop();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutPowerStateImpl);

private:

    /// @brief:    Getter handler of the Notifier field
    /// @details:  This function is registered with ara::com. Ara::com
    ///            clients can call this function via Get() interface
    ///            to retrieve the current value of field
    /// @returns   ara::core::Future<ara::sm::PowerStateType>
    ara::core::Future<ara::sm::PowerStateType> handleGet() const;
    void handlePowerStateMsg(Message &msg);
    void setDefault();
private:
    msg_loop::EventHelper _event_helper;
    // Instance of TriggerOut_OsmState Skeleton class
    ara::sm::skeleton::TriggerOut_Power_StateSkeleton m_skelTriggerOutPowerState;
    mutable std::mutex _osm_state_mutex{};
    ara::sm::PowerStateType _current_power_state;
};
}  // namespace eh
}  // namespace stm

#endif  // TRIGGEROUTOSMSTATESKELETONIMPL_HPP_INCLUDED
