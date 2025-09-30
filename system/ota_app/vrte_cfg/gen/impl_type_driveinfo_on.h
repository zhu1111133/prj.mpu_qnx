#ifndef IMPL_TYPE_DRIVEINFO_ON_H
#define IMPL_TYPE_DRIVEINFO_ON_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_driveinfo_on.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_averagepower_sincepoweron.h"
#include "impl_type_averagespeed_sincepoweron.h"
#include "impl_type_drivingdistance_sincepoweron.h"
#include "impl_type_drivingtime_sincepoweron.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using DriveInfo_ON = struct DriveInfo_ON {
                        Drivingtime_SincePowerON m_Drivingtime_SincePowerON;
                        Drivingdistance_SincePowerON m_Drivingdistance_SincePowerON;
                        AverageSpeed_SincePowerON m_AverageSpeed_SincePowerON;
                        AveragePower_SincePowerON m_AveragePower_SincePowerON;
                      };

#endif

