#ifndef IMPL_TYPE_STRUCT_TBOXVERSIONINFO_H
#define IMPL_TYPE_STRUCT_TBOXVERSIONINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_tboxversioninfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_strvar_armversion.h"
#include "impl_type_strvar_ecuhardwarenumber.h"
#include "impl_type_strvar_ecusoftwarenumber.h"
#include "impl_type_strvar_hardwareversion.h"
#include "impl_type_strvar_mcuversion.h"
#include "impl_type_strvar_modemversion.h"
#include "impl_type_strvar_productid.h"
#include "impl_type_strvar_tboxversion.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_TBOXVersionInfo = struct Struct_TBOXVersionInfo {
                                  StrVar_TBoxVersion m_TBoxVersion;
                                  StrVar_ECUHardwareNumber m_ECUHardwareNumber;
                                  StrVar_ECUSoftwareNumber m_ECUSoftwareNumber;
                                  StrVar_ProductID m_ProductID;
                                  StrVar_HardwareVersion m_HardwareVersion;
                                  StrVar_MCUVersion m_MCUVersion;
                                  StrVar_ARMVersion m_ARMVersion;
                                  StrVar_ModemVersion m_ModemVersion;
                                };

#endif

