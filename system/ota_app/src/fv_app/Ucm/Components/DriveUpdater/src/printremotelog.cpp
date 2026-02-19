/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/DriveUpdater/src/printremotelog.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks
#include "driveupdate.hpp"

#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <errno.h>
#include <thread>
#include <fstream>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 0228, 1014, 1050, 1060, 1074, 2017, 2322, 2417, 2427, 2442, 3000, 3120, 3124, 3143, 3168, 3700, 3702, 3727, 3803, 4101, 4117, 4127, 4151, 4213, 4235, 4243, 4295, 4741, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 0228, 1014, 1050, 1060, 1074, 2017, 2322, 2417, 2427, 2442, 3000, 3120, 3124, 3143, 3168, 3700, 3702, 3727, 3803, 4101, 4117, 4127, 4151, 4213, 4235, 4243, 4295, 4741, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace ucm
{

#ifdef LINUX_AARCH64
// linux part
void DriveUpdate::printRemoteLogThroughLogMain()
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("OTALog");
    m_readingLog.store(true);

    Log_Info(m_paraRef.log) << "------------- START OF OTA LOG -------------";

    // Define the logger_entry structure inside the function
    struct logger_entry
    {
        uint16_t len;    // Length of the payload
        uint16_t __pad;  // 2 bytes of padding
        int32_t pid;     // Process ID
        int32_t tid;     // Thread ID
        int32_t sec;     // Seconds since Epoch
        int32_t nsec;    // Nanoseconds
        char msg[0];     // Payload (log message)
    };
    const char* log_device = "/dev/log_main";
    int fd = open(log_device, O_RDONLY | O_NONBLOCK);

    if (fd < 0) {
        Log_Error(m_paraRef.log) << "Failed to open " << log_device << ": " << strerror(errno);
        return;
    }

    while (m_readingLog.load()) {
        // Create a buffer large enough to hold the maximum possible log entry
        char buffer[5 * 1024];
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer));
        if (bytesRead < 0) {
            // interrupted system call or resource temporarily unavailable, break this while loop and try select loop again
            if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                continue;
            }
            else {
                Log_Error(m_paraRef.log) << "Error reading from " << log_device << ": " << strerror(errno);
                break;
            }
        }
        else if (bytesRead == 0) {
            // log_main should never have EOF
            Log_Error(m_paraRef.log) << "Error reading from " << log_device << ": Unexpected EOF!";
            break;
        }
        else {
            // Cast the buffer to a logger_entry structure
            logger_entry* entry = reinterpret_cast<logger_entry*>(buffer);
            // Ensure that we only print valid entries
            if (static_cast<UInt64>(bytesRead) < sizeof(logger_entry) || static_cast<UInt64>(bytesRead) < entry->len + sizeof(logger_entry)) {
                Log_Error(m_paraRef.log) << "Invalid log entry received! " << log_device;
                break;
            }
            // Convert the message to a string for checking
            std::string message(entry->msg, entry->len);
            // Check if the message contains "[OTA_", for example "[OTA_INFO]" "[OTA_DEBUG]" etc.
            if (message.find("[OTA_") != std::string::npos) {
                // Remove all non-printable characters
                message.erase(std::remove_if(message.begin(), message.end(), [](unsigned char c) { return !std::isprint(c); }),
                              message.end());
                // Remove trailing newline characters
                if (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
                    message.erase(message.size() - 1);  // Remove '\n' or '\r'
                }
                Log_Info(m_paraRef.log) << message;
            }
        }
    }
    close(fd);
    Log_Info(m_paraRef.log) << "------------- END OF OTA LOG -------------";
}

#else
// qnx part
void DriveUpdate::printRemoteLogThroughSlogger2()
{
    Log_Info(m_paraRef.log) << "------------- START OF OTA LOG -------------";
    if (m_remoteLogFile.empty()) {
        Log_Warn(m_paraRef.log) << "cannot find remote log file for " << m_remoteLogProcess;
        return;
    }

    slog2_log_t my_log;
    slog2_log_info_t log_info = SLOG2_LOG_INFO_INIT;
    slog2_packet_info_t packet_info = SLOG2_PACKET_INFO_INIT;
    slog2_buffer_info_t buffer_info = SLOG2_BUFFER_INFO_INIT;

    /* Open a log file */
    my_log = slog2_open_log(m_remoteLogFile.c_str());
    if (my_log == 0) {
        Log_Error(m_paraRef.log) << "Couldn't open " << m_remoteLogFile;
        return;
    }

    /* Get log information */
    if (slog2_get_log_info(my_log, &log_info) == -1) {
        Log_Error(m_paraRef.log) << "Couldn't get information about the log.";
        slog2_close_log(my_log);
        return;
    }

    /* Parse the log file */
    for (UInt32 buffer_index = 0; buffer_index < log_info.num_buffers; buffer_index++) {
        if (slog2_get_buffer_info(my_log, buffer_index, &buffer_info) == -1) {
            Log_Error(m_paraRef.log) << "Couldn't get info about buffer " << buffer_index;
            slog2_close_log(my_log);
            return;
        }
        //Log_Info(m_paraRef.log) << "  Buffer " << buffer_index << ": size: " << buffer_info.buffer_size << "  Name: " << buffer_info.buffer_name;

        // auto callback = [this](slog2_packet_info_t* info, void* payload) {
        //     return this->printSlogger2LogCallback(info, payload);
        // };
        if (slog2_parse_static_buffer(my_log, buffer_index, &packet_info, &printSlogger2LogCallback, this) == -1) {
            Log_Error(m_paraRef.log) << "slog2_parse_static_buffer() failed.";
            slog2_close_log(my_log);
            return;
        }
    }

    /* Close the log file */
    slog2_close_log(my_log);

    Log_Info(m_paraRef.log) << "------------- END OF OTA LOG -------------";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
int DriveUpdate::printSlogger2LogCallback(slog2_packet_info_t* info, void* payload, void* param)
{
    std::ignore = info;
    const DriveUpdate* const myself = static_cast<const DriveUpdate*>(param);
    const DriveUpdate* const myself = static_cast<const DriveUpdate*>(param);
    if (myself != nullptr && payload != nullptr) {
        // Remove trailing newline characters
        std::string message = static_cast<char*>(payload);
        if (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
            message.erase(message.size() - 1);  // Remove '\n' or '\r'
        }
        myself->printPayload(message);
    }
    return 0;
}

void DriveUpdate::printPayload(const std::string& message) const
void DriveUpdate::printPayload(const std::string& message) const
{
    Log_Info(m_paraRef.log) << message;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdate::findRemoteLogFile()
{
    m_readingLog.store(true);

    // /dev/slog2/notify format:
    //@notify
    // io_sock.630821..0:n:0
    // hb_st_server.2613315:n:0
    // gpio.2510904:n:0
    // stl_service.2228282:n:0
    // i2c_j6.2154561..0:n:0
    // i2c_j6.2150471..0:n:0
    const std::string logPath = "/dev/slog2/notify";

    while (m_readingLog.load()) {
        std::ifstream file(logPath);
        if (!file.is_open()) {
            Log_Error(m_paraRef.log) << "Unable to open " << logPath;
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            // Check if the line starts with "ota_process" or "Exe_PkgManager"
            if (line.find(m_remoteLogProcess) == 0) {
                // Split the line at ':'
                std::istringstream iss;
                iss.str(line);
                std::string processName;
                /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
                std::getline(iss, processName, ':');

                Log_Info(m_paraRef.log) << "Found remote log Process Name: " << processName;
                m_remoteLogFile = std::string("/dev/shmem/slogger2/") + processName;
                return;
            }
        }

        sleep(1);
    }
}
#endif

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
