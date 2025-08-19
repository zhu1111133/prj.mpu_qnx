/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_BENCHMARK_CONFIG_H
#define PERSISTENCY_BENCHMARK_CONFIG_H

#include <string>
#ifdef ENABLE_LOGGER
    #include "ara/log/common.h"
#endif

constexpr uint32_t KB = 1024;
constexpr uint32_t MB = 1024 * KB;
constexpr uint32_t GB = 1024 * MB;

const std::string testDeployPath("/opt/vrte/dynamic/str-bnchmrk");
const std::string kvsPhysicalPath = testDeployPath + "/dbfiles/testbenchmark.csv";
const std::string fsPhysicalPath = testDeployPath + "/dbfiles/testbenchmark";
const std::string fstreamPhysicalPath = testDeployPath + "/dbfiles/testbenchmarkfstream";
const std::string testLogId("PERB");
const std::string
    qnxSelfFile("/proc/self/exefile");  // Qnx has a special file for a process to get information about itself
#ifdef ENABLE_LOGGER
const ara::log::LogLevel DEFAULT_LOG_LEVEL = ara::log::LogLevel::kVerbose;
#endif

constexpr auto DEFAULT_GEN_KEYS = 1000;
constexpr auto DEFAULT_FILE_ARRAY_SIZE = 2 * MB;

constexpr auto RAND_DATA_MAX_STR_LEN = 8 * KB;

constexpr auto kvsPortShrtName("portPR_STR_Test_Kvs");
constexpr auto fileArrayPortShrtName("portPR_STR_Test_file");
constexpr auto fileArrayName("testbenchmark");

#endif  // PERSISTENCY_BENCHMARK_CONFIG_H
