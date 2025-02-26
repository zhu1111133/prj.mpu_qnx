/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef REDUNDANCY_RECOVERY_CONFIG_H
#define REDUNDANCY_RECOVERY_CONFIG_H

#include <string>
#ifdef ENABLE_LOGGER
    #include "ara/log/common.h"
#endif
#include "tests/common/PersistencyElementSetup.h"

const std::string testDeployPath("/opt/vrte/dynamic");
const std::string testLoggerPath = testDeployPath;
const std::string testLogId("PERB");
const std::string testDbPath = testDeployPath + "/str-test-dbfiles";
const std::string
    qnxSelfFile("/proc/self/exefile");  // Qnx has a special file for a process to get information about itself
#ifdef ENABLE_LOGGER
const ara::log::LogLevel DEFAULT_LOG_LEVEL = ara::log::LogLevel::kOff;
#endif

constexpr auto GEN_KEYS = 10;
constexpr auto GEN_VAL_STR_LEN = 16;
constexpr auto GEN_FILEARR_LINES = 10;
constexpr auto GEN_FILEARR_STR_LEN = 128;

constexpr auto kvsMoNPortShortName("portPR_STR_Test_Kvs_MoN");
const std::string kvsMoNPath = testDbPath + "/TestKvsMoN/user_data";
const std::string kvsMoNMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(kvsMoNPath);
constexpr auto kvsMoNCfgM = 2;
constexpr auto kvsMoNCfgN = 3;
constexpr auto kvsCrcPortShortName("portPR_STR_Test_Kvs_Crc");
const std::string kvsCrcPath = testDbPath + "/TestKvsCrc/user_data";
const std::string kvsCrcMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(kvsCrcPath);
constexpr auto kvsMoNCrcPortShortName("portPR_STR_Test_Kvs_MonCrc");
const std::string kvsMoNCrcPath = testDbPath + "/TestKvsCRCMoN/user_data";
const std::string kvsMoNCrcMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(kvsMoNCrcPath);
constexpr auto kvsMoNCrcCfgM = 2;
constexpr auto kvsMoNCrcCfgN = 3;
constexpr auto faMoNPortShortName("portPR_STR_Test_File_MoN");
const std::string faTestFileName = "TestFile";
const std::string faMoNStorageName = "TestFileMoN";
const std::string faMoNPath = testDbPath + "/" + faMoNStorageName + "/user_data";
const std::string faMoNFullPath = faMoNPath + "/" + faTestFileName;
const std::string faMoNMasterFullPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(faMoNFullPath);
constexpr auto faMoNCfgM = 2;
constexpr auto faMoNCfgN = 3;
constexpr auto faCrcPortShortName("portPR_STR_Test_File_Crc");
const std::string faCrcStorageName = "TestFileCrc";
const std::string faCrcPath = testDbPath + "/" + faCrcStorageName + "/user_data";
const std::string faCrcFullPath = faCrcPath + "/" + faTestFileName;
const std::string faCrcMasterFullPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(faCrcFullPath);
constexpr auto faMoNCrcPortShortName("portPR_STR_Test_File_MonCrc");
const std::string faMoNCrcStorageName = "TestFileMoNCRC";
const std::string faMoNCrcPath = testDbPath + "/" + faMoNCrcStorageName + "/user_data";
const std::string faMoNCrcFullPath = faMoNCrcPath + "/" + faTestFileName;
const std::string faMoNCrcMasterFullPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(faMoNCrcFullPath);
constexpr auto faMoNCrcCfgM = 2;
constexpr auto faMoNCrcCfgN = 3;
const std::string backupSuffix("_test_backup");

#endif  // REDUNDANCY_RECOVERY_CONFIG_H
