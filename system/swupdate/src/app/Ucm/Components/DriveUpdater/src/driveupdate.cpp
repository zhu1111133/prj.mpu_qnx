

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

/// @file         src/app/Ucm/Components/DriveUpdater/inc/dup/driveupdate.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <spawn.h>

#include "driveupdate.hpp"
#include "componentParameterRef.hpp"
#include "event.hpp"

#include "ucmpath.hpp"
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
namespace ucm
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
    Bool progressUpdated = false;
    Bool partNameUpdated = false;

    if (!checkInit()) {
        return false;
    }

    while (true) {
        cycle++;
        progress = otaGetProgress();
        result = otaGetResult();
        otaGetUpdatingImageName(part_name, sizeof(part_name));
        if (result > 0) {
            state = static_cast<ota_update_result_e>(result);
            switch (result) {
            case UPGRADE_NOT_START:
                Log_Debug(m_paraRef.log) << "Current state:"
                                         << otaUpdateResult2Str(state);
                break;
            case UPGRADE_IN_PROGRESS:
                progressUpdated = (m_progress != progress);
                partNameUpdated = (strcmp(part_name, old_part_name) != 0);
                if (progressUpdated || partNameUpdated) {
                    Log_Debug(m_paraRef.log) << "Current state: "
                                             << otaUpdateResult2Str(state) << " progress: "
                                             << progress << "%"
                                             << " updating " << part_name;
                    if (progressUpdated) {
                        m_progress = progress;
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
            }
        }

        std::this_thread::sleep_for(std::chrono::seconds(sleepSec));
    }

    Log_Error(m_paraRef.log) << "monitorUpdate NOT REACHABLE";
    return false;
}

void DriveUpdate::startRemoteLogThread()
{
    m_remoteLogThread = std::thread(&DriveUpdate::printRemoteLog, this);
}

void DriveUpdate::stopRemoteLogThread()
{
    m_endReadLog = true;
    m_remoteLogThread.join();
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

    Log_Info(m_paraRef.log) << "------------- START OF OTA LOG -------------";

    const char* log_device = "/dev/log_main";
    int fd = open(log_device, O_RDONLY);

    if (fd < 0) {
        Log_Error(m_paraRef.log) << "Failed to open " << log_device << ": " << strerror(errno);
        return;
    }

    while (!m_endReadLog) {
        // Create a buffer large enough to hold the maximum possible log entry
        char buffer[4096];
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer));

        if (bytesRead < 0) {
            Log_Error(m_paraRef.log) << "Error reading from " << log_device << ": " << strerror(errno);
            break;
        }

        // Cast the buffer to a logger_entry structure
        logger_entry* entry = reinterpret_cast<logger_entry*>(buffer);

        // Ensure that we only print valid entries
        if (bytesRead < sizeof(logger_entry) || bytesRead < entry->len + sizeof(logger_entry)) {
            Log_Error(m_paraRef.log) << "Invalid log entry received!";
            continue;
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

    close(fd);

    Log_Info(m_paraRef.log) << "------------- END OF OTA LOG -------------";
}

Bool DriveUpdate::deploy(const String& zipPath)
{
    Bool ret = processUpdate(zipPath.c_str());
    return ret;
}

Bool DriveUpdate::checkClonePackage()
{
    if (!swupdate::utl::fileExists(ota_paths::CLONE_ZIP.c_str())) {
        Log_Warn(m_paraRef.log) << ota_paths::CLONE_ZIP << " not exist";
        return false;
    }
    return true;
}

Bool DriveUpdate::clone()
{
    STUB;
    if (!checkClonePackage()) {
        // if there is no clone package, do not clone and return true now
        return true;
    }
    Bool ret = processUpdate(ota_paths::CLONE_ZIP.c_str());
    return ret;
}

Bool DriveUpdate::revert()
{
    Bool ret = clone();
    if (ret) {
        ret = updateNorFlashMain();
    }
    clearFlags();
    return ret;
}

Bool DriveUpdate::updateNorFlashBak()
{
    if (!checkInit()) {
        return false;
    }
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_M2B_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash bak partitions";
        stopRemoteLogThread();
        return false;
    }
    stopRemoteLogThread();
    return true;
}

Bool DriveUpdate::updateNorFlashMain()
{
    if (!checkInit()) {
        return false;
    }
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_B2M_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash main partitions";
        stopRemoteLogThread();
        return false;
    }
    stopRemoteLogThread();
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
    stopRemoteLogThread();

    Log_Info(m_paraRef.log) << "[Result]Deploy OK!";
    return true;
}

Bool DriveUpdate::setNextBootChain(BootChain bootChain)
{
    STUB;
    UInt8 active = 0;
    UInt8 toSetValue = 0;
    Int32 ret_i = 0;
    Bool ret = false;

    ret = getActivateBootChain(active);
    if (!ret) {
        return ret;
    }

    if (active != 0 && active != 1) {
        Log_Error(m_paraRef.log) << " beyond the available value, active: " << static_cast<UInt32>(active);
        return false;
    }

    if (bootChain == BootChain::kSetActive) {
        toSetValue = (active == 0 ? BootChain_A : BootChain_B);
    }
    else if (bootChain == BootChain::kSetInactive) {
        toSetValue = (active == 0 ? BootChain_B : BootChain_A);
    }
    else {
        Log_Error(m_paraRef.log) << " invalid NextBootChain type" << static_cast<UInt32>(bootChain);
        return false;
    }

    // J6E does not distinguish default/next bootchain, when revert, we would fail to call otaSetPartition, so just return.
    if (toSetValue == active) {
        Log_Info(m_paraRef.log) << "no need to set next bootchain as current bootchain is the correct one";
        return true;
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
    Log_Info(m_paraRef.log) << "set next ret: " << ret << ", " << static_cast<UInt32>(toSetValue) << " " << (toSetValue == BootChain_A ? "A" : "B");

    return ret;
}

Bool DriveUpdate::getActivateBootChain(UInt8& bootChain) const
{
    UInt8 active = 0;
    Int32 ret_i = 0;
    Bool ret = false;

    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaGetPartition(&active);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaGetPartition Failed:" << ret_i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    Log_Info(m_paraRef.log) << "get active ret: " << std::boolalpha << ret;

    if (!ret)
        return ret;
    bootChain = active;
    Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B");
    return ret;
}

void DriveUpdate::storeDeployChain()
{
    UInt8 active = 0;
    UInt8 toSetValue = 0;
    Bool ret = false;

    ret = getActivateBootChain(active);
    if (ret) {
        toSetValue = (active == BootChain_A ? BootChain_B : BootChain_A);
        Log_Info(m_paraRef.log) << "store deploychain(" << static_cast<UInt32>(toSetValue) << ") " << (toSetValue == BootChain_A ? "A" : "B");
        OtaPersistence::setDeployChain(m_paraRef.persistence, static_cast<UInt16>(toSetValue));
    }
}

Bool DriveUpdate::checkDeploy()
{
    Bool ret = checkDeployImpl();
    clearFlags();
    return ret;
}

Bool DriveUpdate::checkDeployImpl()
{
    UInt8 active = 0;
    int32_t ret_i = 0;
    ota_update_owner owner = NORMAL_BOOT;
    Bool ret = false;

    if (!checkInit()) {
        return false;
    }
    ret = getActivateBootChain(active);
    if (ret) {
        UInt8 deployChain = static_cast<UInt8>(OtaPersistence::getDeployChain(m_paraRef.persistence, BootChain_INVALID_ID));
        Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B")
                                << " deployed bootChain(" << static_cast<UInt32>(deployChain) << ") " << (deployChain == BootChain_A ? "A" : "B");
        if (active != deployChain) {
            Log_Error(m_paraRef.log) << "exchange boot chain error";
            return false;
        }

        ret_i = otaGetOwnerFlag(&owner);
        ret = (ret_i == 0);
        if (!ret) {
            Log_Error(m_paraRef.log) << "Get owner flag failed! " << ret_i;
            return false;
        }

        if (owner != OTA_SERVICE) {
            Log_Error(m_paraRef.log) << "owner is not NORMAL_SERVICE";
            return false;
        }

        ret_i = otaCheckUpdate();
        ret = (ret_i == 0);
        if (!ret) {
            Log_Error(m_paraRef.log) << "boot check failed " << ret_i;
            return false;
        }

        ret_i = otaMarkOTASuccessful();
        ret = (ret_i == 0);
        if (!ret) {
            Log_Error(m_paraRef.log) << "mark boot success failed " << ret_i;
            return false;
        }
        return true;
    }

    return false;
}

void DriveUpdate::clearFlags()
{
    Log_Info(m_paraRef.log) << "clear flags";
    otaClearFlags();
    Log_Info(m_paraRef.log) << "clear flags end";
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
