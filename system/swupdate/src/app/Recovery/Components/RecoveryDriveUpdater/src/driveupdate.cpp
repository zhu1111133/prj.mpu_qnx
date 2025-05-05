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
    UInt32 invalidResultCount = 0;
    const UInt32 maxInvalidCount = 60;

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
            }
            // we got valid result before, now we get invalid result, probably horizon ota_process crash
            if (gotValidResult) {
                Log_Error(m_paraRef.log) << "got valid result before, return" << result;
                return false;
            }
            else {
                // horizon ota_process might never run, let's break out
                invalidResultCount++;
                if (invalidResultCount >= maxInvalidCount) {
                    Log_Error(m_paraRef.log) << "Never get valid result, exceeded maximum invalid result count, exiting.";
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
    if (m_readingLog.load()) {
        Log_Info(m_paraRef.log) << "reading log thread is running";
        return;
    }
#ifdef LINUX_AARCH64
    m_remoteLogThread = std::thread(&DriveUpdate::printRemoteLogThroughLogMain, this);
#else
    m_remoteLogThread = std::thread(&DriveUpdate::findRemoteLogFile, this);
#endif
}

void DriveUpdate::stopRemoteLogThread()
{
    Log_Info(m_paraRef.log) << "Stopping OTA LOG thread";
    m_readingLog.store(false);
    if (m_remoteLogThread.joinable()) {
        m_remoteLogThread.join();
    }
    Log_Info(m_paraRef.log) << "Stop OTA LOG thread done";
}

void DriveUpdate::printRemoteLog()
{
#ifdef QNX_AARCH64
    // For the Linux platform, we flash while printing the written log from /dev/log_main in another thread.
    // For the QNX platform, after flashing, we read all the OTA logs from slogger2 for output
    printRemoteLogThroughSlogger2();
#endif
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
    // For QNX, flashing log is in /dev/shmem/slogger2/Exe_PkgManager.<pid>
    m_remoteLogProcess = "Exe_PkgManager";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_M2B_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash bak partitions";
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();
    Log_Info(m_paraRef.log) << "end update nor flash back partitions";
    return true;
}

Bool DriveUpdate::updateNorFlashMain()
{
    if (!checkInit()) {
        return false;
    }
    Log_Info(m_paraRef.log) << "start update nor flash main partitions";
    // For QNX, flashing log is in /dev/shmem/slogger2/Exe_PkgManager.<pid>
    m_remoteLogProcess = "Exe_PkgManager";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_B2M_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash main partitions";
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();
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

    // For QNX, flashing log is in /dev/shmem/slogger2/ota_process.<pid>
    m_remoteLogProcess = "ota_process";
    startRemoteLogThread();
    ret = otaRequestStart(pPkgPath, OTA_SERVICE);
    if (ret < 0) {
        stopRemoteLogThread();
        printRemoteLog();
        Log_Error(m_paraRef.log) << "otaRequestStart failed";
        return false;
    }

    if (!monitorUpdate()) {
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }

    updateNorFlashBak();

    ret = otaMarkOTASuccessful();
    if (ret != 0) {
        Log_Warn(m_paraRef.log) << "mark boot success failed " << ret;
    }
    clearFlags();

    stopRemoteLogThread();
    printRemoteLog();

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
