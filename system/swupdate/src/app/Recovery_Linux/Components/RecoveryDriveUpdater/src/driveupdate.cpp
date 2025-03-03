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

/// @file         src/app/Recovery_Linux/Components/RecoveryDriveUpdater/src/driveupdate.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#include <spawn.h>

#include "driveupdate.hpp"
#include "componentParameterRef.hpp"
#include "event.hpp"

#include "recoverypath.hpp"
#include "fileUtility.hpp"

#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <errno.h>
#include <thread>

namespace bosch
{
namespace bsw
{
namespace recovery
{
//DriveUpdate* DriveUpdate::m_instance = nullptr;
//std::once_flag DriveUpdate::m_instanceFlag;

DriveUpdate::DriveUpdate(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
    , m_inited{false}
{
    initOTALib();
}

DriveUpdate::~DriveUpdate()
{
    deinitOTALib();
}

Bool DriveUpdate::initOTALib() noexcept
{
    Int32 ret = otaInitLib();
    if (ret < 0) {
        Log_Error(m_paraRef.log) << "otaInitLib failed";
        m_inited = false;
    }
    else {
        Log_Info(m_paraRef.log) << "otaInitLib succeed";
        m_inited = true;
    }
    return m_inited;
}

void DriveUpdate::deinitOTALib() noexcept
{
    Int32 ret = otaDeinitLib();
    if (ret < 0) {
        Log_Error(m_paraRef.log) << "otaDeinitLib failed";
    }
    else {
        Log_Info(m_paraRef.log) << "otaDeinitLib succeed";
    }
    m_inited = false;
}

const Char* DriveUpdate::otaUpdateResult2Str(ota_update_result result)
{
    const Char* cstr = nullptr;

    switch (result) {
    case UPGRADE_NOT_START:
        cstr = "UPGRADE_NOT_START";
        break;
    case UPGRADE_IN_PROGRESS:
        cstr = "UPGRADE_IN_PROGRESS";
        break;
    case UPGRADE_SUCCESS:
        cstr = "UPGRADE_SUCCESS";
        break;
    case UPGRADE_FAILED:
        cstr = "UPGRADE_FAILED";
        break;
    default:
        cstr = "ota_update_result type error!";
        break;  // Not reached
    }

    return cstr;
}

Bool DriveUpdate::checkInit()
{
    if (!m_inited) {
        initOTALib();
    }
    return m_inited;
}

Bool DriveUpdate::monitorUpdate() noexcept
{
    UInt32 sleepSec = 1U;
    Char part_name[ARRAY_64] = {0};
    Char old_part_name[ARRAY_64] = {0};
    ota_update_result_e state = UPGRADE_NOT_START;
    UInt32 progress = 0;
    Int32 result = 0;
    UInt32 cycle = 0;
    Bool gotValidResult = false;
    Bool progressUpdated = false;
    Bool partNameUpdated = false;

    // workaround for customer need updated progress within 1 minute, let's increase 5% if no update for 30 seconds
    std::chrono::steady_clock::time_point previousUpdateTime = std::chrono::steady_clock::now();
    const std::chrono::seconds updateThreshold(30);

    if (!checkInit()) {
        return false;
    }

    while (true) {
        cycle++;
        progress = otaGetProgress();
        result = otaGetResult();
        otaGetUpdatingImageName(part_name, sizeof(part_name));
        if (result > 0) {
            gotValidResult = true;
            state = static_cast<ota_update_result_e>(result);
            switch (result) {
            case UPGRADE_NOT_START:
                Log_Debug(m_paraRef.log) << "Current state:"
                                         << otaUpdateResult2Str(state);
                break;
            case UPGRADE_IN_PROGRESS:
                progressUpdated = (m_progress < progress);
                partNameUpdated = (strcmp(part_name, old_part_name) != 0);
                if (progressUpdated || partNameUpdated) {
                    Log_Debug(m_paraRef.log) << "Current state: "
                                             << otaUpdateResult2Str(state) << " progress: "
                                             << progress << "%"
                                             << " updating " << part_name;
                    if (progressUpdated) {
                        m_progress = progress;
                        previousUpdateTime = std::chrono::steady_clock::now();
                    }
                    if (partNameUpdated) {
                        strcpy(old_part_name, part_name);
                    }
                }
                break;
            case UPGRADE_FAILED:
                otaGetUpdatingImageName(part_name, sizeof(part_name));
                Log_Debug(m_paraRef.log) << "Current state:"
                                         << otaUpdateResult2Str(state) << " image: "
                                         << part_name << " exit";
                return false;
            case UPGRADE_SUCCESS:
                Log_Debug(m_paraRef.log) << "Current state:"
                                         << otaUpdateResult2Str(state)
                                         << " exit";
                // in case that progress is not 100 though update finished
                m_progress = 100;
                return true;
            default:
                Log_Error(m_paraRef.log) << "Invalid state: " << otaUpdateResult2Str(state);
                return false;
            }
        }
        else {
            // looks like the first cycle otaGetResult() always return invalid value
            if (cycle != 1) {
                Log_Error(m_paraRef.log) << "otaGetResult failed " << result;
                // we got valid result before, now we get invalid result, probably update_process crash
                if (gotValidResult) {
                    Log_Error(m_paraRef.log) << "got valid result before, return" << result;
                    return false;
                }
            }
        }

        // workaround for customer need updated progress within 1 minute, let's increase 5% if no update for 30 seconds
        std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        if (now - previousUpdateTime > updateThreshold) {
            m_progress = std::min(m_progress + 5, 99U);
            Log_Debug(m_paraRef.log) << "Progress updated to " << m_progress << "% due to no updates for 30 seconds.";
            previousUpdateTime = now;
        }

        std::this_thread::sleep_for(std::chrono::seconds(sleepSec));
    }

    Log_Error(m_paraRef.log) << "monitorUpdate NOT REACHABLE";
    return false;
}

void DriveUpdate::startRemoteLogThread()
{
    /*if (m_readingLog.load()) {
        Log_Info(m_paraRef.log) << "reading log thread is running";
        return;
    }
    m_remoteLogThread = std::thread(&DriveUpdate::printRemoteLog, this);*/
}

void DriveUpdate::stopRemoteLogThread()
{
    /*Log_Info(m_paraRef.log) << "Stopping OTA LOG thread";
    m_readingLog.store(false);
    if (m_remoteLogThread.joinable()) {
        m_remoteLogThread.join();
    }
    Log_Info(m_paraRef.log) << "Stop OTA LOG thread done";*/
}

void DriveUpdate::printRemoteLog()
{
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
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("OTALog");
    m_readingLog.store(true);

    Log_Info(m_paraRef.log) << "------------- START OF OTA LOG -------------";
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

Bool DriveUpdate::deploy(const String& zipPath)
{
    Bool ret = processUpdate(zipPath.c_str());
    return ret;
}

Bool DriveUpdate::updateNorFlashBak()
{
    if (!checkInit()) {
        return false;
    }
    Log_Info(m_paraRef.log) << "start update nor flash back partitions";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_M2B_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash bak partitions";
        stopRemoteLogThread();
        return false;
    }
    stopRemoteLogThread();
    Log_Info(m_paraRef.log) << "end update nor flash back partitions";
    return true;
}

Bool DriveUpdate::updateNorFlashMain()
{
    if (!checkInit()) {
        return false;
    }
    Log_Info(m_paraRef.log) << "start update nor flash main partitions";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_B2M_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash main partitions";
        stopRemoteLogThread();
        return false;
    }
    stopRemoteLogThread();
    Log_Info(m_paraRef.log) << "end update nor flash main partitions";
    return true;
}

Bool DriveUpdate::processUpdate(const Char* pPkgPath) noexcept
{
    m_progress = 1;
    Int32 ret = 0;
    Log_Debug(m_paraRef.log) << "Pkg path: " << pPkgPath;

    if (!checkInit()) {
        return false;
    }

    startRemoteLogThread();
    ret = otaRequestStart(pPkgPath, OTA_SERVICE);
    if (ret < 0) {
        stopRemoteLogThread();
        Log_Error(m_paraRef.log) << "otaRequestStart failed";
        return false;
    }

    if (!monitorUpdate()) {
        stopRemoteLogThread();
        return false;
    }

    updateNorFlashBak();

    ret = otaMarkOTASuccessful();
    if (ret != 0) {
        Log_Warn(m_paraRef.log) << "mark boot success failed " << ret;
    }
    clearFlags();

    stopRemoteLogThread();

    Log_Info(m_paraRef.log) << "[Result]Deploy OK!";
    return true;
}

Bool DriveUpdate::setNextBootChain(const String& bootChain)
{
    Int32 ret_i = 0;
    Bool ret = false;
    UInt8 toSetValue = 0;
    if (bootChain == "A") {
        toSetValue = BootChain_A;
    }
    else {
        toSetValue = BootChain_B;
    }
    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaSetPartition(toSetValue);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaSetPartition Failed:" << ret_i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return ret;
}

void DriveUpdate::clearFlags()
{
    Log_Info(m_paraRef.log) << "clear flags";
    otaClearFlags();
    Log_Info(m_paraRef.log) << "clear flags end";
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
