#ifndef IMPL_TYPE_IDT_STRUCT_GNSS_REFPMPMONENTRIES_H
#define IMPL_TYPE_IDT_STRUCT_GNSS_REFPMPMONENTRIES_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_idt_struct_gnss_refpmpmonentries.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_idt_val_gnss_refunsignedchartype.h"
#include "impl_type_idt_val_gnss_refunsignedlongtype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using IDT_Struct_Gnss_RefPMPMonEntries = struct IDT_Struct_Gnss_RefPMPMonEntries {
                                            IDT_Val_Gnss_RefUnsignedLongType Ttag;
                                            IDT_Val_Gnss_RefUnsignedLongType Status;
                                            IDT_Val_Gnss_RefUnsignedLongType LockTime;
                                            IDT_Val_Gnss_RefUnsignedLongType CenterFrequency;
                                            IDT_Val_Gnss_RefUnsignedCharType Cno;
                                            IDT_Val_Gnss_RefUnsignedCharType CnoFrac;
                                            IDT_Val_Gnss_RefUnsignedCharType Rfpga;
                                            IDT_Val_Gnss_RefUnsignedCharType Ebno;
                                          };

#endif

