#ifndef IMPL_TYPE_SYSINFO_H
#define IMPL_TYPE_SYSINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_sysinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>
#include "impl_type_string.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 19, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using SysInfo = struct SysInfo {
                   string socVersion;
                   string mcuVersion;
                   string mcuVersion_slave;
                   uint32_t socBoardId;
                   uint32_t mcuBoardId;
                   uint32_t mcuBoardId_slave;
                   string manufacturerLogisticSoftwarePartNumber;
                   string manufacturerEcuSoftwareVersionNumber;
                   string systemSupplierIdentifier;
                   string bootloaderVersion;
                   string bootloaderVersion_slave;
                   string hardwareNumber;
                   string pcba_dmc;
                   string pcba_dmc_slave;
                   string socVariant;
                   string versionHDMap;
                   string internalBuildId;
                 };

#endif

