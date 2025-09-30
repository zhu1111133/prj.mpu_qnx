#ifndef IMPL_TYPE_IDT_STRUCT_GNSS_MEDATA_H
#define IMPL_TYPE_IDT_STRUCT_GNSS_MEDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_idt_struct_gnss_medata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_idt_val_gnss_refunsignedchartype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using IDT_Struct_Gnss_MEData = struct IDT_Struct_Gnss_MEData {
                                  IDT_Val_Gnss_RefUnsignedCharType ObsCno_L1;
                                  IDT_Val_Gnss_RefUnsignedCharType TrackedSats_L1;
                                  IDT_Val_Gnss_RefUnsignedCharType ObsCno_L5;
                                  IDT_Val_Gnss_RefUnsignedCharType TrackedSats_L5;
                                };

#endif

