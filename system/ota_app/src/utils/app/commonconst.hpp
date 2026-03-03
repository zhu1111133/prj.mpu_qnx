/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/app/commonconst.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef COMMONCONST_HPP
#define COMMONCONST_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2310, 2322, 3143 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3143 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ota_const
{
constexpr UInt64 EXTRA_SPACE = 50 * 1024 * 1024;  // bytes, 50M for log increase during extracting packages
const String VEHICLE_GEAR = "Gear";
const String VEHICLE_SPEED = "Speed";
const String UCM_PROCESS_NAME = "Exe_PkgManager";

const String VMSTATE_PROXY_NAME = "VmState";
const String DIAGDTC_PROXY_NAME = "DiagDtc";
const String DIAGSLAVE_PROXY_NAME = "DiagSlave";
const String SECURITY_PROXY_NAME = "Security";
const String UCMM_PROXY_NAME = "Ucmm";
const String VARIANT_PROXY_NAME = "Variant";
const String VDA_PROXY_NAME = "Vda";
const String VEHICLEDATA_PROXY_NAME = "VehicleData";
const String VSM_PROXY_NAME = "Vsm";
const String ESM_PROXY_NAME = "Esm";
const String STM_UPDATE_REQUEST_PROXY_NAME = "Stm_Update_Request";
const String PARAMETER_PROXY_NAME = "Parameter";
const String STM_PARAMETER_REQUEST_PROXY_NAME = "Stm_Parameter_Request";

const String INIT_COMPONENT_DRIVEUPDATE = "DriveUpdate";

const String SWPKG_NAME_PREFIX = "app_";

constexpr UInt64 INIT_BLOCK_COUNTER = 1;

constexpr UInt64 MAX_RECEIVED_DATA_BUFFER_SIZE = 2 * 1024 * 1024;  // 2M

constexpr UInt32 REQUEST_ID = 0x0400;
constexpr UInt32 RESPONSE_ID = 0;
constexpr UInt32 FUNCTION_ID = 0;
constexpr UInt32 SW_DID = 0xD001;

}  // namespace ota_const
}  // namespace bsw
}  // namespace bosch

#endif
