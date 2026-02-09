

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
#include <fstream>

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
        Log_Error(m_paraRef.log) << "otaInitLib failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        m_inited = false;
    }
    else {
        Log_Info(m_paraRef.log) << "otaInitLib succeed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        m_inited = true;
    }
    return m_inited;
}

void DriveUpdate::deinitOTALib() noexcept
{
    Int32 ret = otaDeinitLib();
    if (ret < 0) {
        Log_Error(m_paraRef.log) << "otaDeinitLib failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    }
    else {
        Log_Info(m_paraRef.log) << "otaDeinitLib succeed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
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
    const UInt32 sleepSec = 1U;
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
                                         << otaUpdateResult2Str(state) /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                break;
            case UPGRADE_IN_PROGRESS:
                progressUpdated = (m_progress < progress);
                partNameUpdated = (strcmp(part_name, old_part_name) != 0);
                if (progressUpdated || partNameUpdated) {
                    Log_Debug(m_paraRef.log) << "Current state: "
                                             << otaUpdateResult2Str(state) << " progress: "
                                             << progress << "%"
                                             << " updating " << part_name /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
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
                                         << part_name << " exit" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                return false;
            case UPGRADE_SUCCESS:
                Log_Debug(m_paraRef.log) << "Current state:"
                                         << otaUpdateResult2Str(state)
                                         << " exit" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                // in case that progress is not 100 though update finished
                m_progress = 100;
                return true;
            default:
                Log_Error(m_paraRef.log) << "Invalid state: " << otaUpdateResult2Str(state) /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                return false;
            }
        }
        else {
            // looks like the first cycle otaGetResult() always return invalid value
            if (cycle != 1) {
                Log_Error(m_paraRef.log) << "otaGetResult failed " << result /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
            }
            // we got valid result before, now we get invalid result, probably horizon ota_process crash
            if (gotValidResult) {
                Log_Error(m_paraRef.log) << "got valid result before, return" << result /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                return false;
            }
            else {
                // horizon ota_process might never run, let's break out
                invalidResultCount++;
                if (invalidResultCount >= maxInvalidCount) {
                    Log_Error(m_paraRef.log) << "Never get valid result, exceeded maximum invalid result count, exiting." /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
                    return false;
                }
            }
        }

        // workaround for customer need updated progress within 1 minute, let's increase 5% if no update for 30 seconds
        const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        if (now - previousUpdateTime > updateThreshold) {
            m_progress = std::min(m_progress + 5, 99U);
            Log_Debug(m_paraRef.log) << "Progress updated to " << m_progress << "% due to no updates for 30 seconds." /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
            previousUpdateTime = now;
        }

        std::this_thread::sleep_for(std::chrono::seconds(sleepSec));
    }

    Log_Error(m_paraRef.log) << "monitorUpdate NOT REACHABLE" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    return false;
}

void DriveUpdate::startRemoteLogThread()
{
    if (m_readingLog.load()) {
        Log_Info(m_paraRef.log) << "reading log thread is running" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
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
    Log_Info(m_paraRef.log) << "Stopping OTA LOG thread" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    m_readingLog.store(false);
    if (m_remoteLogThread.joinable()) {
        m_remoteLogThread.join();
    }
    Log_Info(m_paraRef.log) << "Stop OTA LOG thread done" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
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
    const Bool ret = processUpdate(zipPath.c_str());
    return ret;
}

Bool DriveUpdate::checkClonePackage()
{
    const Bool ret = swupdate::utl::fileExists(ota_paths::CLONE_ZIP.c_str());
    if (!ret) {
        Log_Warn(m_paraRef.log) << ota_paths::CLONE_ZIP << " not exist";
        return false;
    }
    return true;
}

Bool DriveUpdate::partitionsync()
{
    STUB;
    Log_Info(m_paraRef.log) << "start sync partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    if (!checkInit()) {
        return false;
    }
    
    // For QNX, flashing log is in /dev/shmem/slogger2/Exe_PkgManager.<pid>
    m_remoteLogProcess = "Exe_PkgManager";
	if (ota_set_owner(OTA_SERVICE) != 0) {
		return false;
	}
    startRemoteLogThread();
    if (otaPartitionSync() < 0) {
        Log_Error(m_paraRef.log) << "failed to sync partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();
    Log_Info(m_paraRef.log) << "end sync partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    return true;
}


// For J6B, need call otaPartitionSync() to perform the partition sync
Bool DriveUpdate::clone()
{
    const Bool ret = partitionsync();
    //skip the nor flash bak partition sync
    // if (ret) {
    //     ret = updateNorFlashMain();
    // }
    clearFlags();
    return ret;
}

Bool DriveUpdate::revert()
{
    const Bool ret = clone();
    // For J6B, confirmed with Horizon, no need perform back up for back partitions
    // if (ret) {
    //     ret = updateNorFlashMain();
    // }
    // clearFlags();
    return ret;
}

Bool DriveUpdate::updateNorFlashBak()
{
    if (!checkInit()) {
        return false;
    }
    Log_Info(m_paraRef.log) << "start update nor flash back partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    // For QNX, flashing log is in /dev/shmem/slogger2/Exe_PkgManager.<pid>
    m_remoteLogProcess = "Exe_PkgManager";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_M2B_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash bak partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();
    Log_Info(m_paraRef.log) << "end update nor flash back partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    return true;
}

Bool DriveUpdate::updateNorFlashMain()
{
    if (!checkInit()) {
        return false;
    }
    Log_Info(m_paraRef.log) << "start update nor flash main partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    // For QNX, flashing log is in /dev/shmem/slogger2/Exe_PkgManager.<pid>
    m_remoteLogProcess = "Exe_PkgManager";
    startRemoteLogThread();
    if (otaCloneBackPart(HSM_B2M_CMD) < 0) {
        Log_Error(m_paraRef.log) << "failed to update nor flash main partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();
    Log_Info(m_paraRef.log) << "end update nor flash main partitions" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    return true;
}

Bool DriveUpdate::processUpdate(const Char* pPkgPath) noexcept
{
    m_progress = 1;
    Int32 ret = 0;
    Log_Debug(m_paraRef.log) << "Pkg path: " << pPkgPath /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;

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
        Log_Error(m_paraRef.log) << "otaRequestStart failed" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }

    if (!monitorUpdate()) {
        stopRemoteLogThread();
        printRemoteLog();
        return false;
    }
    stopRemoteLogThread();
    printRemoteLog();

    Log_Info(m_paraRef.log) << "[Result]Deploy OK!" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    return true;
}

Bool DriveUpdate::setNextBootChain(BootChainType bootChain)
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
        Log_Error(m_paraRef.log) << " beyond the available value, active: " << static_cast<UInt32>(active) /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }

    if (bootChain == BootChainType::kSetActive) {
        toSetValue = (active == 0 ? BootChain_A : BootChain_B);
    }
    else if (bootChain == BootChainType::kSetInactive) {
        toSetValue = (active == 0 ? BootChain_B : BootChain_A);
    }
    else {
        Log_Error(m_paraRef.log) << " invalid NextBootChain type" << static_cast<UInt32>(bootChain) /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return false;
    }

    // J6E does not distinguish default/next bootchain, when revert, we would fail to call otaSetPartition, so just return.
    if (toSetValue == active) {
        Log_Info(m_paraRef.log) << "no need to set next bootchain as current bootchain is the correct one" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        return true;
    }

    for (UInt32 retryCount = 0; retryCount < 3; retryCount++) {
        ret_i = otaSetPartition(toSetValue);
        ret = (ret_i == 0);
        if (ret) {
            break;
        }
        Log_Error(m_paraRef.log) << "otaSetPartition Failed:" << ret_i /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    Log_Info(m_paraRef.log) << "set next ret: " << ret << ", " << static_cast<UInt32>(toSetValue) << " " << (toSetValue == BootChain_A ? "A" : "B") /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;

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
        Log_Error(m_paraRef.log) << "otaGetPartition Failed:" << ret_i /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    Log_Info(m_paraRef.log) << "get active ret: " << std::boolalpha << ret /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;

    if (!ret)
        return ret;
    bootChain = active;
    Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B") /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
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
        Log_Info(m_paraRef.log) << "store deploychain(" << static_cast<UInt32>(toSetValue) << ") " << (toSetValue == BootChain_A ? "A" : "B") /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        OtaPersistence::setDeployChain(m_paraRef.persistence, static_cast<UInt16>(toSetValue));
    }
}

Bool DriveUpdate::checkDeploy()
{
    const Bool ret = checkDeployImpl();
    // can not clear flags after check deploy, need perform partition sync.
    // clearFlags();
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
    // return false when boot chain error, other cases only log warning
    ret = getActivateBootChain(active);
    if (ret) {
        UInt8 deployChain = static_cast<UInt8>(OtaPersistence::getDeployChain(m_paraRef.persistence, BootChain_INVALID_ID));
        Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B")
                                << " deployed bootChain(" << static_cast<UInt32>(deployChain) << ") " << (deployChain == BootChain_A ? "A" : "B") /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
        if (active != deployChain) {
            Log_Error(m_paraRef.log) << "exchange boot chain error" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
            return false;
        }

        ret_i = otaGetOwnerFlag(&owner);
        if (ret_i != 0) {
            Log_Warn(m_paraRef.log) << "Get owner flag failed! " << ret_i;
        }
        else if (owner != OTA_SERVICE) {
            Log_Warn(m_paraRef.log) << "owner is not OTA_SERVICE";
        }

        ret_i = otaCheckUpdate();
        if (ret_i != 0) {
            Log_Warn(m_paraRef.log) << "boot check failed " << ret_i;
        }

        ret_i = otaMarkOTASuccessful();
        if (ret_i != 0) {
            Log_Warn(m_paraRef.log) << "mark boot success failed " << ret_i;
        }
        return true;
    }

    return false;
}

void DriveUpdate::clearFlags()
{
    Log_Info(m_paraRef.log) << "clear flags" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
    otaClearFlags();
    Log_Info(m_paraRef.log) << "clear flags end" /* PRQA S 2442 EOF #RB_DEVIATION_PJ-W3_qacpp_2442 */;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

