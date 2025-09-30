#ifndef IMPL_TYPE_STRUCT_BLEMODULEINFO_H
#define IMPL_TYPE_STRUCT_BLEMODULEINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_blemoduleinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_enum_blekeyfilling.h"
#include "impl_type_strvar_blemastermac.h"
#include "impl_type_strvar_blemasterver.h"
#include "impl_type_strvar_bleslaverleftmac.h"
#include "impl_type_strvar_bleslaverleftver.h"
#include "impl_type_strvar_bleslaverrearmac.h"
#include "impl_type_strvar_bleslaverrearver.h"
#include "impl_type_strvar_bleslaverrightmac.h"
#include "impl_type_strvar_bleslaverrightver.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 11, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_BleModuleInfo = struct Struct_BleModuleInfo {
                                StrVar_BleMasterMac m_BleMasterMac;
                                StrVar_BleSlaverLeftMac m_BleSlaverLeftMac;
                                StrVar_BleSlaverRightMac m_BleSlaverRightMac;
                                StrVar_BleSlaverRearMac m_BleSlaverRearMac;
                                StrVar_BleMasterVer m_BleMasterVer;
                                StrVar_BleSlaverLeftVer m_BleSlaverLeftVer;
                                StrVar_BleSlaverRightVer m_BleSlaverRightVer;
                                StrVar_BleSlaverRearVer m_BleSlaverRearVer;
                                Enum_BleKeyFilling m_BleKeyFilling;
                              };

#endif

