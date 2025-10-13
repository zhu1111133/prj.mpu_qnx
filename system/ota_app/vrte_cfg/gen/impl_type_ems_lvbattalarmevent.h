#ifndef IMPL_TYPE_EMS_LVBATTALARMEVENT_H
#define IMPL_TYPE_EMS_LVBATTALARMEVENT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_ems_lvbattalarmevent.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_ems_onoff.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using EMS_LvBattAlarmEvent = struct EMS_LvBattAlarmEvent {
                                EMS_OnOff m_lowSocAlarmStatus;
                              };

#endif

