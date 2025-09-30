#ifndef IMPL_TYPE_IDT_STRUCT_GNSS_PMPMONDATA_H
#define IMPL_TYPE_IDT_STRUCT_GNSS_PMPMONDATA_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_idt_struct_gnss_pmpmondata.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_idt_val_gnss_refunsignedchartype.h"
#include "impl_type_idt_ary_gnss_refrsrv02.h"
#include "impl_type_idt_ary_gnss_refpmpmondatablocks.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using IDT_Struct_Gnss_PmpMonData = struct IDT_Struct_Gnss_PmpMonData {
                                      IDT_Val_Gnss_RefUnsignedCharType Version;
                                      IDT_Val_Gnss_RefUnsignedCharType nEntries;
                                      IDT_Ary_Gnss_RefRsrv02 Reserved1;
                                      IDT_Ary_Gnss_RefPmpMonDataBlocks MonEntries;
                                    };

#endif

