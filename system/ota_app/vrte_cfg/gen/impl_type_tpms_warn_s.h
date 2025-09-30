#ifndef IMPL_TYPE_TPMS_WARN_S_H
#define IMPL_TYPE_TPMS_WARN_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_tpms_warn_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_tpms_warhighpressure.h"
#include "impl_type_tpms_warhightemp.h"
#include "impl_type_tpms_waridduplicated.h"
#include "impl_type_tpms_waridinvalid.h"
#include "impl_type_tpms_warleak.h"
#include "impl_type_tpms_warlowbat.h"
#include "impl_type_tpms_warlowpressure.h"
#include "impl_type_tpms_warmissing.h"
#include "impl_type_tpms_warsensfault.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 11, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using TPMS_Warn_S = struct TPMS_Warn_S {
                       TPMS_WarIDInvalid m_WarID_Invalid;
                       TPMS_WarIDDuplicated m_WarID_Duplicated;
                       TPMS_WarMissing m_WarMissing;
                       TPMS_WarLowBat m_WarLowBat;
                       TPMS_WarLeak m_WarLeak;
                       TPMS_WarHighPressure m_WarHighPressure;
                       TPMS_WarLowPressure m_WarLowPressure;
                       TPMS_WarHighTemp m_WarHighTemp;
                       TPMS_WarSensFault m_WarSensFault;
                     };

#endif

