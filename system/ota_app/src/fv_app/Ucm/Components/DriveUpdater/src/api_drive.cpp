/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/DriveUpdater/src/api_drive.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include "api_drive.h"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// PRQA S 1040, 4283 EOF # 1040 pragma usage; 4283 function argument type mismatch

using bosch::bsw::Char;
inline const Char* logComponentName() { return "api_drive"; }

namespace bosch
{
namespace bsw
{
namespace ucm
{
namespace api
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wwrite-strings"
#pragma GCC diagnostic ignored "-Wsign-compare"
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool updateHsmBak(ComponentParameterRef& paraRef)
{
    Int32 ret = 0;
    UInt8 flash_bak_update = 0;
    update_part_t update_part = {0};
    // coverity[unclassified_parse_warning] Implicit conversion from string literal to char* is required because get_file_lock is an immutable SDK API expecting a non-const pointer. The string literal is read-only and safe as the function does not modify the input.
    /* Create a writable copy of the lock file path to avoid passing string literal to API expecting non-const char* */
    char otaLockFile[] = OTA_LOCK_FILE;
    if (get_file_lock(&otaLockFile[0]) != 0) {
        Log_Error(paraRef.log) << "get flock failed";
        return false;
    }

    ret = ota_get_part_array(&update_part);
    if (ret < 0) {
        Log_Error(paraRef.log) << "Failed to get updated partition";
        return false;
    }
    Log_Info(paraRef.log) << "sync part num" << update_part.num;
    for (UInt32 i = 0; i < update_part.num; i++) {
        if ((update_part.type[i] == BAK) &&
            (update_part.medium[i] == OTA_NOR)) {
            Log_Info(paraRef.log) << "found hsm bak";
            flash_bak_update = 1;
        }
    }

    if (flash_bak_update == 1) {
        Log_Info(paraRef.log) << "syncing hsm bak";
        ret = ota_sync_back_part(HSM_M2B_CMD);
        if (ret < 0) {
            Log_Error(paraRef.log) << "BAK part sync failed";
            return false;
        }
    }
    else {
        Log_Info(paraRef.log) << "not find hsm bak, no need to sync";
    }
    // coverity[unclassified_parse_warning] Implicit conversion from string literal to char* is required because put_file_lock is an immutable SDK API expecting a non-const pointer. The string literal is read-only and safe as the function does not modify the input.
    if (put_file_lock(&otaLockFile[0]) != 0) {
        Log_Error(paraRef.log) << "release flock failed";
    }
    return true;
}
#pragma GCC diagnostic pop

}  // namespace api
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
