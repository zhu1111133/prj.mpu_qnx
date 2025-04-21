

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

#ifdef QNX_AARCH64
#ifdef __cplusplus
extern "C" {
#endif
#include <sys/shutdown.h>  //for qnx shutdown API
#include "hb_shutdown.h"   //for hb shutdown API

#ifdef __cplusplus
}
#endif
#endif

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
    Log_Info(m_paraRef.log) << "System Reset";
    ::sleep(1);

#ifdef QNX_AARCH64
    Log_Info(m_paraRef.log) << "shutdown system ...";
    shutdown_mode_set(SHUTDOWN_MODE_SYS_REBOOT);
    shutdown_system(SHUTDOWN_REBOOT, FLAG_VERBOSE);
#else
    Log_Info(m_paraRef.log) << "reboot system ...";
    std::ignore = ::system("reboot");
#endif
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch