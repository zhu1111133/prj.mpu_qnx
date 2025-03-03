//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <getopt.h>
#include <sched.h>

#ifdef __QNXNTO__
#    include <fcntl.h>
#    include <sys/procfs.h>
#else
#    include <sys/wait.h>
#    include <unistd.h>

#    include <cstring>
#endif

#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>
#include <vector>

using TimestampInMilliSec = std::uint64_t;

// prototypes
bool parseResourceMonitorArguments(int argc, char** argv, uint64_t& measureIntervalSec_r, uint64_t& numberOfSamples_r,
                                   char* binaryCommandTokens_p[21]);
bool parseBinaryArguments(const std::string& binaryCommandRaw_r, char* binaryCommandTokens_p[21]);
bool executeBinary(const uint64_t& measureIntervalSec_r, const uint64_t& numberOfSamples_r,
                   char* binaryCommandTokens_p[21]);
bool recordMeasurements(const int pid, const uint64_t& measureIntervalSec_r, const uint64_t& numberOfSamples_r,
                        char* binaryCommandTokens_p[21]);
TimestampInMilliSec takeTimestamp();

/// @brief Main function of Resource monitor
/// @details Resource monitor runs in target and starts specified binary and takes raw measurements for cpu load and
/// memory data. These raw measurements are further processed during test execution in python test framework.
/// To see error/console messages, open /tmp/resmo*.log
/// @param [in] argc    Command line argument size
/// @param [in] argv    Command line argument array
/// @return             Resource monitor is successful (true), failure (false)
int main(int argc, char** argv)
{
    bool isSuccess{false};
    uint64_t measureIntervalSec{1U};
    // default behavior: store all samples until child process is killed or test is stopped.
    uint64_t numberOfSamples{UINT64_MAX};
    char* binaryCommandTokens_p[21];

    isSuccess = parseResourceMonitorArguments(argc, argv, measureIntervalSec, numberOfSamples, binaryCommandTokens_p);
    if (isSuccess)
    {
        isSuccess = executeBinary(measureIntervalSec, numberOfSamples, binaryCommandTokens_p);
    }

    if (isSuccess)
    {
        return EXIT_SUCCESS;
    }
    else
    {
        return EXIT_FAILURE;
    }
}

/// @brief Parse arguments for resource monitor
/// @details Parse arguments for resource monitor and update argument variables
/// example:
/// command line: ./resmo -i 1 -n 10 -b '/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd'
/// output: measureIntervalSec_r: 1
/// output: numberOfSamples_r: 10
/// output: binaryCommand_r: "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
/// output: binaryCommandTokens_p: {&<binarypath>, &<binarg1>, &<binarg2>, NULL}
/// @param [in] argc                    Command line argument size
/// @param [in] argv                    Command line argument array
/// @param [out] measureIntervalSec_r   Measurement interval in seconds
/// @param [out] numberOfSamples_r      Number of samples
/// @param [out] binaryCommandTokens_p  Pointer to binary path and individual binary argument for execution
/// @return                             Parsing is successful (true), failure (false)
bool parseResourceMonitorArguments(int argc, char** argv, uint64_t& measureIntervalSec_r, uint64_t& numberOfSamples_r,
                                   char* binaryCommandTokens_p[21])
{
    bool isSuccess{true};
    int32_t optionIterator{' '};
    std::string binaryCommand{""};
    bool flagInterval{false}, flagSample{true}, flagBinaryCommand{false};

    static const char shortOptions[] = "hi:n:b:";
    static const struct option longOptions[] = {{"help", no_argument, NULL, 'h'},
                                                {"interval", required_argument, NULL, 'i'},
                                                {"sample", required_argument, NULL, 'n'},
                                                {"binary", required_argument, NULL, 'b'},
                                                {NULL, no_argument, NULL, 0x0}};

    while ((optionIterator = getopt_long(argc, argv, shortOptions, longOptions, NULL)) != -1)
    {
        switch (optionIterator)
        {
            case 'h':
                std::cout << "Usage: resmo [options]" << std::endl;
                std::cout << " -h, --help        "
                             "print the help message"
                          << std::endl;
                std::cout << " -i, --interval    "
                             "measurement interval (in seconds) for resource monitor"
                          << std::endl;
                std::cout << " -n, --sample      "
                             "number of samples for resource monitor (default: UINT64_MAX)"
                          << std::endl;
                std::cout << " -b, --binary      "
                             "absolute path (with arguments) of binary for which resource is monitored"
                          << std::endl;
                std::cout << " Example:" << std::endl;
                std::cout << "  resmo -i 1 -n 10 -b '/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd'"
                          << std::endl;
                break;
            case 'i':
                measureIntervalSec_r = strtoul(optarg, NULL, 0);
                flagInterval = true;
                break;
            case 'n':
                numberOfSamples_r = strtoul(optarg, NULL, 0);
                flagSample = true;
                break;
            case 'b':
            {
                binaryCommand = optarg;
                flagBinaryCommand = true;
                isSuccess = parseBinaryArguments(binaryCommand, binaryCommandTokens_p);
                if (!isSuccess)
                {
                    std::cerr << "ERROR: Parsing binary arguments failed." << std::endl;
                }
                else
                {
                    std::cout << "DEBUG: binaryCommand: " << binaryCommand << std::endl;
                    for (auto iter{0U}; binaryCommandTokens_p[iter] != NULL; iter++)
                    {
                        std::cout << "DEBUG: Token " << iter << ": " << static_cast<char*>(binaryCommandTokens_p[iter])
                                  << std::endl;
                    }
                }
            }
            break;

            default:
                std::cerr << "ERROR: Unknown option. Refer usage: resmo -h" << std::endl;
                isSuccess = false;
        }
        if (!isSuccess)
        {
            break;
        }
    }
    if (isSuccess && (!(flagInterval && flagSample && flagBinaryCommand)))
    {
        std::cerr << "ERROR: Mandatory options are missing. Refer usage: resmo -h" << std::endl;
        isSuccess = false;
    }
    return isSuccess;
}

/// @brief Parse binary path and arguments
/// @details Parse binary path and arguments for execution of binary for which resources are monitored.
/// example:
/// input: binaryCommandRaw_r: "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
/// static: binaryPath: "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
/// static: binaryArgList: {}
/// output: binaryCommandTokens_p: {&binaryPath, NULL}
/// @param [in] binaryCommandRaw_r        Full command for binary execution
/// @param [out] binaryCommandTokens_p    Pointer to binary path and individual binary argument for execution
/// @return                               Parsing is successful (true), failure (false)
bool parseBinaryArguments(const std::string& binaryCommandRaw_r, char* binaryCommandTokens_p[21])
{
    bool isSuccess{true};
    // Constraints:
    // binaryPath : 200 characters (without null)
    // binaryArgList : 19 arguments with argument length: 30 (without null)
    // static type is used for pointer reference outside this function (dynamic allocation is avoided.)
    static char binaryPath[201];
    static char binaryArgList[19][31];

    // 1. Separate tokens using space delimiter
    // example:
    // input: binaryCommandRaw_r: "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
    // output: tokens: {"/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"}
    std::vector<std::string> tokens;
    std::size_t nextTokenEnd = binaryCommandRaw_r.find_first_of(" ");
    std::string remainingStr = binaryCommandRaw_r;
    while (nextTokenEnd != std::string::npos)
    {
        const std::string token = remainingStr.substr(0U, nextTokenEnd);
        tokens.push_back(token);
        remainingStr = remainingStr.substr(nextTokenEnd + 1U);
        nextTokenEnd = remainingStr.find_first_of(" ");
    }
    tokens.push_back(remainingStr);

    // 2. Update binary path and argument list
    // example:
    // input: tokens: {"/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"}
    // output: binaryPath: "/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd"
    // output: binaryArgList: {}
    // output: binaryCommandTokens_p: {&binaryPath, &binaryArgList[0][0], &binaryArgList[1][0], ..., NULL}
    uint32_t iterLoop1{0U}, iterArg1{0U}, argSize{0U};
    for (auto token : tokens)
    {
        std::size_t tokenLength = token.length();
        if ((iterLoop1 == 0U) && (tokenLength > 200U))
        {
            std::cerr << "ERROR: Binary path is very long. (Maximum characters: 200)" << std::endl;
            isSuccess = false;
        }
        else if ((iterLoop1 > 0U) && ((iterArg1 == 19U) || (tokenLength > 30U)))
        {
            std::cerr << "ERROR: Argument length or size is large. (Maximum length: 30, Maximum arguments: 19)"
                      << std::endl;
            isSuccess = false;
        }
        else if (iterLoop1 == 0U)
        {
            // tokenLength + 1 includes null character.
            strncpy(binaryPath, token.c_str(), tokenLength + 1U);
        }
        else
        {
            strncpy(binaryArgList[iterArg1], token.c_str(), tokenLength + 1U);
            iterArg1++;
        }
        iterLoop1++;

        if (!isSuccess)
        {
            break;
        }
    }

    // assign pointer to binary path and command line arguments
    if (isSuccess)
    {
        argSize = iterArg1;

        auto iterLoop2{0U};
        for (auto iterArg2{0U}; iterLoop2 < (argSize + 1U); iterLoop2++)
        {
            if (iterLoop2 == 0U)
            {
                binaryCommandTokens_p[iterLoop2] = &binaryPath[0U];
            }
            else
            {
                binaryCommandTokens_p[iterLoop2] = &binaryArgList[iterArg2][0U];
                iterArg2++;
            }
        }
        binaryCommandTokens_p[iterLoop2] = NULL;
    }

    return isSuccess;
}

/// @brief Execute binary
/// @details Execute binary and record measurements
/// @param [in] measureIntervalSec_r   Measurement interval in seconds
/// @param [in] numberOfSamples_r      Number of samples
/// @param [in] binaryCommandTokens_p  Pointer to binary path and individual binary argument for execution
/// @return                            Execution is successful (true), failure (false)
bool executeBinary(const uint64_t& measureIntervalSec_r, const uint64_t& numberOfSamples_r,
                   char* binaryCommandTokens_p[21])
{
    bool isSuccess{true};
    const int pid = fork();
    if (pid < 0)
    {
        std::cerr << "fork failed" << std::endl;
        isSuccess = false;
    }
    else if (pid == 0)
    {
        // child process starts here
        const int maxPrio = sched_get_priority_max(SCHED_FIFO);
        struct sched_param param
        {
        };
        param.sched_priority = maxPrio;

        const int result = sched_setscheduler(getpid(), SCHED_FIFO, &param);
        if (maxPrio == -1 || result == -1)
        {
            std::cerr << "Unable to change thread priority" << std::endl;
            isSuccess = false;
        }

        if (isSuccess)
        {
            if (execv(static_cast<char*>(binaryCommandTokens_p[0]), binaryCommandTokens_p) == -1)
            {
                std::cerr << "execv failed with error: " << errno << std::endl;
                isSuccess = false;
            }
        }
    }
    else
    {
        isSuccess = recordMeasurements(pid, measureIntervalSec_r, numberOfSamples_r, binaryCommandTokens_p);

        // wait for child process to terminate
        int status;
        waitpid(pid, &status, 0);
    }
    return isSuccess;
}

#ifdef __QNXNTO__
// QNX

/// @brief Record raw measurements
/// @details Record raw measurements of binary for resource monitor
/// @param [in] pid                    Pid of executed binary
/// @param [in] measureIntervalSec_r   Measurement interval in seconds
/// @param [in] numberOfSamples_r      Number of samples
/// @param [in] binaryCommandTokens_p  Pointer to binary path and individual binary argument lists for execution
/// @return                            Recording is successful (true), failure (false)
bool recordMeasurements(const int pid, const uint64_t& measureIntervalSec_r, const uint64_t& numberOfSamples_r,
                        char* binaryCommandTokens_p[21])
{
    bool isSuccess{true};
    std::ofstream log_cpu_load_raw, log_memory_data_raw;

    log_cpu_load_raw.open("/tmp/resmo_cpu_load_raw.log");
    if (!log_cpu_load_raw.is_open())
    {
        std::cerr << "Cannot open resmo_cpu_load_raw file" << std::endl;
        isSuccess = false;
    }
    log_memory_data_raw.open("/tmp/resmo_memory_data_raw.log");
    if (!log_memory_data_raw.is_open())
    {
        std::cerr << "Cannot open resmo_memory_data_raw file" << std::endl;
        isSuccess = false;
    }

    // 1. Update common values
    log_cpu_load_raw << "Target: QNX" << std::endl;
    log_cpu_load_raw << std::endl << "=============COMMON_VALUES_MARKER=============" << std::endl << std::endl;

    log_memory_data_raw << "Target: QNX" << std::endl;
    std::string binPath(static_cast<char*>(binaryCommandTokens_p[0]));
    log_memory_data_raw << ("BinaryPath: " + binPath) << std::endl;
    log_memory_data_raw << ("Path: /proc/" + std::to_string(pid) + "/pmap") << std::endl;
    log_memory_data_raw << std::endl << "=============COMMON_VALUES_MARKER=============" << std::endl << std::endl;

    uint64_t countSample{0U};
    int status;
    // condition: child process is still running
    while (isSuccess && (waitpid(pid, &status, WNOHANG) == 0))
    {
        std::this_thread::sleep_for(std::chrono::seconds(measureIntervalSec_r));
        TimestampInMilliSec currTimestampMilliSec = takeTimestamp();

        // 2. Measure cpu load
        const std::string asPath{"/proc/" + std::to_string(pid) + "/as"};
        int fd = open(asPath.c_str(), O_RDONLY);
        if (fd == -1)
        {
            std::cerr << "Cannot open path " << asPath << std::endl;
            isSuccess = false;
            break;
        }

        debug_thread_t debug_data;
        memset(&debug_data, 0, sizeof(debug_data));

        std::uint64_t suTimeNanoSecTotal = 0;
        auto tid{1U};
        for (;; tid++)
        {
            debug_data.tid = tid;
            if (devctl(fd, DCMD_PROC_TIDSTATUS, &debug_data, sizeof(debug_data), NULL) == EOK)
            {
                suTimeNanoSecTotal += debug_data.sutime;
            }
            else
            {
                break;
            }
        }
        close(fd);

        // After the process has started, the sutime is only zero if the process is no longer running.
        // In this case we do not want to mess up the results with zero as last measurement
        if (suTimeNanoSecTotal > 0)
        {
            log_cpu_load_raw << ("Timestamp(ms): " + std::to_string(currTimestampMilliSec)) << std::endl;
            log_cpu_load_raw << ("sutime(ns): " + std::to_string(suTimeNanoSecTotal)) << std::endl;
            log_cpu_load_raw << std::endl << "=============SAMPLE_END_MARKER=============" << std::endl << std::endl;
        }

        // 3. Update memory data
        const std::string pmap_path = "/proc/" + std::to_string(pid) + "/pmap";
        std::ifstream file_pmap(pmap_path);
        if (!file_pmap.is_open())
        {
            std::cerr << "Cannot open /proc/" + std::to_string(pid) + "/pmap file" << std::endl;
            isSuccess = false;
            break;
        }
        for (auto iter{0U}; file_pmap.good(); iter++)
        {
            std::string line;
            getline(file_pmap, line);
            if ((iter == 0U) && (line.length() > 0))
            {
                log_memory_data_raw << ("Timestamp: " + std::to_string(currTimestampMilliSec)) << std::endl;
            }
            log_memory_data_raw << line << std::endl;
        }
        file_pmap.close();
        log_memory_data_raw << "=============SAMPLE_END_MARKER=============" << std::endl << std::endl;

        countSample++;

        if ((!isSuccess) || (countSample == numberOfSamples_r))
        {
            break;
        }
    }

    log_cpu_load_raw.close();
    log_memory_data_raw.close();

    return isSuccess;
}
#else
// Linux

/// @brief Record raw measurements
/// @details Record raw measurements of binary for resource monitor
/// @param [in] pid                    Pid of executed binary
/// @param [in] measureIntervalSec_r   Measurement interval in seconds
/// @param [in] numberOfSamples_r      Number of samples
/// @param [in] binaryCommandTokens_p  Pointer to binary path and individual binary argument lists for execution
/// @return                            Recording is successful (true), failure (false)
bool recordMeasurements(const int pid, const uint64_t& measureIntervalSec_r, const uint64_t& numberOfSamples_r,
                        char* binaryCommandTokens_p[21])
{
    bool isSuccess{true};
    std::ofstream log_cpu_load_raw, log_memory_data_raw;

    log_cpu_load_raw.open("/tmp/resmo_cpu_load_raw.log");
    if (!log_cpu_load_raw.is_open())
    {
        std::cerr << "Cannot open resmo_cpu_load_raw file" << std::endl;
        return false;
    }
    log_memory_data_raw.open("/tmp/resmo_memory_data_raw.log");
    if (!log_memory_data_raw.is_open())
    {
        std::cerr << "Cannot open resmo_memory_data_raw file" << std::endl;
        return false;
    }

    // 1. Update common values
    log_cpu_load_raw << "Target: Linux" << std::endl;
    long clockTicksPerSecTmp = sysconf(_SC_CLK_TCK);
    if (clockTicksPerSecTmp == -1)
    {
        std::cerr << "Error getting clock ticks per second via sysconf(_SC_CLK_TCK)" << std::endl;
        return false;
    }
    std::string clockTickPerSec = std::to_string(clockTicksPerSecTmp);
    log_cpu_load_raw << ("ClockTicksPerSecond: " + clockTickPerSec) << std::endl;
    log_cpu_load_raw << ("Path: /proc/" + std::to_string(pid) + "/stat") << std::endl;
    log_cpu_load_raw << std::endl << "=============COMMON_VALUES_MARKER=============" << std::endl << std::endl;

    log_memory_data_raw << "Target: Linux" << std::endl;
    std::string binPath(static_cast<char*>(binaryCommandTokens_p[0]));
    log_memory_data_raw << ("BinaryPath: " + binPath) << std::endl;
    log_memory_data_raw << ("Path: /proc/" + std::to_string(pid) + "/smaps") << std::endl;
    log_memory_data_raw << std::endl << "=============COMMON_VALUES_MARKER=============" << std::endl << std::endl;

    uint64_t countSample{0U};
    int status;

    // condition: child process is still running
    while (isSuccess && (waitpid(pid, &status, WNOHANG) == 0))
    {
        std::this_thread::sleep_for(std::chrono::seconds(measureIntervalSec_r));
        TimestampInMilliSec currTimestampMilliSec = takeTimestamp();

        // 2. Update cpu load data
        const std::string stat_path = "/proc/" + std::to_string(pid) + "/stat";
        std::ifstream file_stat(stat_path);
        if (!file_stat.is_open())
        {
            std::cerr << "Cannot open /proc/" + std::to_string(pid) + "/stat file" << std::endl;
            isSuccess = false;
            break;
        }
        for (auto iter{0U}; file_stat.good(); iter++)
        {
            std::string line;
            getline(file_stat, line);
            if ((iter == 0U) && (line.length() > 0))
            {
                log_cpu_load_raw << ("Timestamp(ms): " + std::to_string(currTimestampMilliSec)) << std::endl;
            }
            log_cpu_load_raw << line << std::endl;
        }
        file_stat.close();
        log_cpu_load_raw << "=============SAMPLE_END_MARKER=============" << std::endl << std::endl;

        // 3. Update memory data
        const std::string smaps_path = "/proc/" + std::to_string(pid) + "/smaps";
        std::ifstream file_smaps(smaps_path);
        if (!file_smaps.is_open())
        {
            std::cerr << "Cannot open /proc/" + std::to_string(pid) + "/smaps file" << std::endl;
            isSuccess = false;
            break;
        }
        for (auto iter{0U}; file_smaps.good(); iter++)
        {
            std::string line;
            getline(file_smaps, line);
            if ((iter == 0U) && (line.length() > 0))
            {
                log_memory_data_raw << ("Timestamp(ms): " + std::to_string(currTimestampMilliSec)) << std::endl;
            }
            log_memory_data_raw << line << std::endl;
        }
        file_smaps.close();
        log_memory_data_raw << "=============SAMPLE_END_MARKER=============" << std::endl << std::endl;

        countSample++;

        if ((!isSuccess) || (countSample == numberOfSamples_r))
        {
            break;
        }
    }

    log_cpu_load_raw.close();
    log_memory_data_raw.close();

    return isSuccess;
}
#endif

/// @brief Provide timestamp in milliseconds
/// @details Provide timestamp in milliseconds using monotonic system clock
/// @return Current timestamp in milliseconds
TimestampInMilliSec takeTimestamp()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}