#ifndef IMPL_TYPE_DMSMONITORSTS_H
#define IMPL_TYPE_DMSMONITORSTS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_dmsmonitorsts.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_dms_enum_driverpresence.h"
#include "impl_type_dms_enum_status.h"
#include "impl_type_driver_enum_abnormalbehavior.h"
#include "impl_type_driver_enum_drowsinesslevel.h"
#include "impl_type_driver_enum_eyeonroad.h"
#include "impl_type_driver_enum_gazeregion.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using DMSMonitorSts = struct DMSMonitorSts {
                         Driver_enum_EyeOnRoad m_EyesOnRoad;
                         Driver_enum_GazeRegion m_GazeRegion;
                         Driver_enum_DrowsinessLevel m_FatigueLevel;
                         Dms_enum_DriverPresence m_DriverPresence;
                         Driver_enum_AbnormalBehavior m_DriverAbnormal;
                         Dms_enum_Status m_DmsStatus;
                       };

#endif

