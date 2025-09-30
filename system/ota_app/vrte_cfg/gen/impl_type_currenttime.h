#ifndef IMPL_TYPE_CURRENTTIME_H
#define IMPL_TYPE_CURRENTTIME_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_currenttime.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_currenttimeday.h"
#include "impl_type_currenttimehour.h"
#include "impl_type_currenttimeminute.h"
#include "impl_type_currenttimemonth.h"
#include "impl_type_currenttimesecond.h"
#include "impl_type_currenttimeyear.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using CurrentTime = struct CurrentTime {
                       CurrentTimeYear m_CurrentTimeYear;
                       CurrentTimeMonth m_CurrentTimeMonth;
                       CurrentTimeDay m_CurrentTimeDay;
                       CurrentTimeHour m_CurrentTimeHour;
                       CurrentTimeMinute m_CurrentTimeMinute;
                       CurrentTimeSecond m_CurrentTimeSecond;
                     };

#endif

