#ifndef IMPL_TYPE_VEHEGYMNG_MILGCALCN_H
#define IMPL_TYPE_VEHEGYMNG_MILGCALCN_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_vehegymng_milgcalcn.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_l_u32dec1.h"
#include "impl_type_validdata.h"
#include "impl_type_vel_u16bin1.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using VehEgyMng_MilgCalcn = struct VehEgyMng_MilgCalcn {
                               L_U32DEC1 m_TotMilg;
                               L_U32DEC1 m_TripAMilg;
                               L_U32DEC1 m_TripBMilg;
                               VEL_U16BIN1 m_AvgSpd;
                               ValidData m_TotalOdometer_km_OBDValidData;
                             };

#endif

