#ifndef IMPL_TYPE_STRUCT_ECUVERSION_H
#define IMPL_TYPE_STRUCT_ECUVERSION_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_ecuversion.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_enum_ecutype.h"
#include "impl_type_strvar_ecuverison.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_ECUVersion = struct Struct_ECUVersion {
                             Enum_EcuType m_EcuType;
                             StrVar_EcuVerison m_EcuVerison;
                           };

#endif

