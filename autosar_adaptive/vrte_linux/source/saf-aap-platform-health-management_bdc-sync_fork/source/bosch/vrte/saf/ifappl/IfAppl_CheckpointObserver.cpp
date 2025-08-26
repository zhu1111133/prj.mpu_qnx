//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

CheckpointObserver::CheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId) :
    Observable<CheckpointObserver>(),
    k_configName(f_checkpointCfgName_p),
    k_checkpointId(f_checkpointId),
    isDataLossEvent(false),
    timestamp(0U)
{
    static_cast<void>(0U);
}

uint32_t CheckpointObserver::getId(void) const
{
    return k_checkpointId;
}

timers::NanoSecondType CheckpointObserver::getTimestamp(void) const noexcept
{
    return timestamp;
}

void CheckpointObserver::pushData(const timers::NanoSecondType f_timestamp)
{
    timestamp = f_timestamp;

    // If monotonic system clock fails, set data loss event.
    if (timestamp == 0U)
    {
        setDataLossEvent(true);
    }

    pushResultToObservers();
}

void CheckpointObserver::setDataLossEvent(const bool f_isDataLossEvent)
{
    isDataLossEvent = f_isDataLossEvent;
}

bool CheckpointObserver::getDataLossEvent(void) const
{
    return isDataLossEvent;
}

const char* CheckpointObserver::getConfigName(void) const
{
    return k_configName.c_str();
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
