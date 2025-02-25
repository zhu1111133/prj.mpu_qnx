

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryPowerRequester/powerrequeseter.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>
#include "powerrequeseter.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
PowerRequeseter::PowerRequeseter(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr))
    , m_paraRef{paraRef}
{
    registerEventCallback(MsgId::kRecoveryResetPower,
                          std::bind(&PowerRequeseter::ResetPowerReq, this, std::placeholders::_1));
}
void PowerRequeseter::start()
{
    EventService::start();
}
void PowerRequeseter::stop()
{
    EventService::stop();
}

void PowerRequeseter::ResetPowerReq(Message& msg)
{
    std::ignore = msg;
    Log_Error(m_paraRef.log) << "System Reset";
    ::sleep(1);
    Int32 ret = ::system("echo 1 > /sys/devices/platform/tegra_hv_pm_ctl/trigger_sys_shutdown");

    UInt32 count{0};

    while (ret != 0 && count < 3) {
        Log_Error(m_paraRef.log) << "System Reset Failed, retry";
        ::sleep(1);
        ret = ::system("echo 1 > /sys/devices/platform/tegra_hv_pm_ctl/trigger_sys_shutdown");

        count++;
    }
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch