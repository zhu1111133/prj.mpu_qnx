#ifndef IMPL_TYPE_UPDATEINFO_H
#define IMPL_TYPE_UPDATEINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_updateinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_string.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 14, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using UpdateInfo = struct UpdateInfo {
                      string Active_sparePartNumber;
                      string Active_ecuSerialNumber;
                      string Active_softwareVersionNumber;
                      string Active_hardwareNumber;
                      string Active_supplierIdentifier;
                      string Active_bootloaderVersion;
                      string Inactive_sparePartNumber;
                      string Inactive_ecuSerialNumber;
                      string Inactive_softwareVersionNumber;
                      string Inactive_hardwareNumber;
                      string Inactive_supplierIdentifier;
                      string Inactive_bootloaderVersion;
                    };

#endif

