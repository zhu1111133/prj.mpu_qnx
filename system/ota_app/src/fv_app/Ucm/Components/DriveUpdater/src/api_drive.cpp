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
#pragma GCC diagnostic ignored "-Wrange-loop-construct"
Bool updateHsmBak(ComponentParameterRef& paraRef)
{
    Int32 ret = 0;
    UInt8 flash_bak_update = 0;
    update_part_t update_part = {0};

    if (get_file_lock(OTA_LOCK_FILE) != 0) {
        Log_Error(paraRef.log) << "get flock failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }

    ret = ota_get_part_array(&update_part);
    if (ret < 0) {
        Log_Error(paraRef.log) << "Failed to get updated partition" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }
    Log_Info(paraRef.log) << "sync part num" << update_part.num /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    for (UInt32 i = 0; i < update_part.num; i++) {
        if ((update_part.type[i] == BAK) &&
            (update_part.medium[i] == OTA_NOR)) {
            Log_Info(paraRef.log) << "found hsm bak" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
            flash_bak_update = 1;
        }
    }

    if (flash_bak_update == 1) {
        Log_Info(paraRef.log) << "syncing hsm bak" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        ret = ota_sync_back_part(HSM_M2B_CMD);
        if (ret < 0) {
            Log_Error(paraRef.log) << "BAK part sync failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
            return false;
        }
    }
    else {
        Log_Info(paraRef.log) << "not find hsm bak, no need to sync" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    }

    if (put_file_lock(OTA_LOCK_FILE) != 0) {
        Log_Error(paraRef.log) << "release flock failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    }
    return true;
}
#pragma GCC diagnostic pop

}  // namespace api
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
