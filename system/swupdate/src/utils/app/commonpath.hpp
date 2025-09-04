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

/// @file         src/lib/app/commonpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef COMMONPATH_HPP
#define COMMONPATH_HPP

namespace bosch
{
namespace bsw
{
namespace ota_paths
{

    #if 0
    std::string getOtaDataDir() {
        // get from env
        if (const char* dir = getenv("OTA_UT_DATA_DIR")) {
            return dir;
        }
    }
    #endif



#ifdef UNIT_TEST
const String OTA_PARTITION_DIR = String(UNIT_TEST_BASE_DIR) + "/tmp";
const String BASE_DIR = OTA_PARTITION_DIR + "/update/bsw";  // base directory for otaclient, ucmm and ucm, don't delete it
#else
///home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/ota
//const String OTA_PARTITION_DIR = "/ota";

//const String OTA_PARTITION_DIR = getenv("OTA_UT_DATA_DIR") + "/ota";

inline const char* ota_base_path = getenv("OTA_UT_DATA_DIR");
inline std::string ota_temp_path = []() -> std::string {
    const char* env = getenv("OTA_UT_DATA_DIR");
    return env ? (std::string(env) + "/ota") : "./dummy/ota";
}();

inline const std::string OTA_PARTITION_DIR = ota_temp_path;


//const String OTA_PARTITION_DIR = "/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/ota";
const String BASE_DIR = OTA_PARTITION_DIR + "/bsw";  // base directory for otaclient, ucmm and ucm, don't delete it
#endif
const String UCM_SOC_UNZIP_DIR = OTA_PARTITION_DIR + "/unzip";  // /ota/unzip is hardcoded by horizon sdk, don't change it
const String OTACLIENT_DIR = BASE_DIR + "/otaclient";           // otaclient directory, could deleted by otaclient process;
const String UCMM_DIR = BASE_DIR + "/ucmm";
const String UCM_DIR = BASE_DIR + "/ucm";  // ucm directory, could deleted by ucm process;
const String FLA_DIR = BASE_DIR + "/fla";  // flash adapter directory
const String LOG_DIR = BASE_DIR + "/log";  // log dir for otaclient, ucmm, ucm
const String ERROR_LOG_FILE = LOG_DIR + "/error.log";
const String FIXME_DIR = BASE_DIR + "/fixme/";  // only for workaround 815 release
const String LOCK_FILE_DIR = BASE_DIR + "/lock";
const String ERROR_LOG_LOCK_FILE = LOCK_FILE_DIR + "/errorloglockfile";
const String FLAG_FILE_DIR = BASE_DIR + "/flag";

#ifdef UNIT_TEST
const String BACKUP_BASE_DIR = String(UNIT_TEST_BASE_DIR) + "/tmp/firmware";  // base backup directory for otaclient, ucmm and ucm, don't delete it
#else
const String BACKUP_BASE_DIR = "/firmware";  // base backup directory for otaclient, ucmm and ucm, don't delete it
#endif
const String BACKUP_UCM_DIR = BACKUP_BASE_DIR + "/ucm";  // backup ucm directory
const String BACKUP_FLA_DIR = BACKUP_BASE_DIR + "/fla";  // flash adapter directory

}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
