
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

/// @file         examples/linux/test_updater.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <errno.h>
#include <thread>
#include <unistd.h>
#include <libgen.h>

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"
#include "asynclogwriter.hpp"
#include "upgradehistory.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "commonpath.hpp"
#include "jsonpersistence.hpp"

extern "C" {
#include "ota_utils.h"
}
// following two files already have extern "C"
#include "hobot_ota_hl.h"
#include "hobot_ota_ll.h"

using namespace std;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
using namespace bosch::bsw::swupdate::per;

#define BootChain_A (0)
#define BootChain_B (1)
#define BootChain_INVALID_ID (64)

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
const std::string UCM_WORK_DIRECTORY = std::string(UCM_DIR.c_str()) + "/pkg";
const std::string UPDATE_FILE = std::string(UCM_DIR.c_str()) + "/app_1.zip";

const std::string UCM_MANIFEST_NAME = "manifest.json";
const std::string MANIFEST_FILE = UCM_WORK_DIRECTORY + "/" + UCM_MANIFEST_NAME;

const std::string CLONE_ZIP = std::string(BACKUP_UCM_DIR.c_str()) + "/clone.zip";

const std::string KEY_UPDATE_MAINIFEST = "update_manifest";
const std::string KEY_ACTION = "action";
const std::string VALUE_ACTION_CLONE = "clone";

const String FORBID_ESME_DIR = FIXME_DIR + "/forbidRequire";
const String RESTORE_ESME_DIR = FIXME_DIR + "/restoreRequire";

const String INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE = FLAG_FILE_DIR + "/inactive_bootchain_unavailable";

}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::log::Logger;
using Percent = swupdate::com::Percent;

class DataMgr final
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
    using Lock = std::lock_guard<Mutex>;
    enum class Step : UInt8
    {
        kUnknown = 0,
        kExtract = 1,
        kUcmInstall = 2,
    };

    /// Explicit parameterized constructor
    explicit DataMgr(Logger::Ptr, swupdate::per::Persistence::Ptr persist) noexcept;

    /// Copy Semantics
    DataMgr(const DataMgr&) = delete;
    /// Move Semantics
    DataMgr(DataMgr&& that) noexcept = delete;
    /// Copy Semantics
    DataMgr& operator=(const DataMgr& that) = delete;
    /// Move Semantics
    DataMgr& operator=(DataMgr&&) = delete;

    /// destructor
    ~DataMgr() = default;

    swupdate::com::UpgradeResultType getUpgradeResult() const;
    void setUpgradeResult(swupdate::com::UpgradeResultType result);
    swupdate::com::ErrorCode getErrorCode() const;
    void setErrorCode(swupdate::com::ErrorCode errorCode);
    Percent getProgress();
    void setProgress(Step step, Percent percent);
    void reset();

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DataMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    UInt8 getStepWeight(Step id);

private:
    Mutex m_gate{};
    Logger::Ptr m_logger;
    swupdate::per::Persistence::Ptr m_persist;
    std::atomic<swupdate::com::UpgradeResultType> m_upgradeResult{swupdate::com::UpgradeResultType::kIdle};
    std::atomic<swupdate::com::ErrorCode> m_errorCode{swupdate::com::ErrorCode::Ok};
    Map<Step, Percent> m_progressMap{};
};

struct ComponentParameterRef
{
    ComponentParameterRef(bosch::bsw::swupdate::log::Logger::Ptr& log, bosch::bsw::swupdate::per::Persistence::Ptr& per, DataMgr::Ptr& dataMgr)
        : log(log)
        , persistence(per)
        , dataMgr(dataMgr)
    {
    }
    bosch::bsw::swupdate::log::Logger::Ptr& log;
    bosch::bsw::swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

class DriveUpdate final
{
public:
    explicit DriveUpdate(ComponentParameterRef& paraRef);
    DriveUpdate(DriveUpdate&&) = delete;
    DriveUpdate(DriveUpdate const&) = delete;
    DriveUpdate& operator=(DriveUpdate&&) = delete;
    DriveUpdate& operator=(DriveUpdate const&) = delete;
    ~DriveUpdate();

    enum class BootChainType : UInt8
    {
        kSetActive = 0x01,
        kSetInactive = 0x02,
    };
    Bool deploy(const String& zipPath);
    Bool clone();
    Bool revert();
    Bool updateNorFlashBak();
    Bool updateNorFlashMain();
    Bool setNextBootChain(BootChainType bootChain);
    void storeDeployChain();
    Bool checkDeploy();
    Bool getActivateBootChain(UInt8& bootChain) const;
    UInt32 getProgress() { return m_progress; }

private:
    Bool initOTALib(void) noexcept;
    void deinitOTALib(void) noexcept;
    Bool checkInit();
    const Char* otaUpdateResult2Str(ota_update_result result);
    Bool monitorUpdate(void) noexcept;
    void startRemoteLogThread();
    void printRemoteLog();
    void stopRemoteLogThread();
    Bool processUpdate(const Char* pPkgPath) noexcept;
    Bool checkDeployImpl();
    void clearFlags();
    Bool checkClonePackage();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DriveUpdate"; }

private:
    ComponentParameterRef& m_paraRef;
    UInt32 m_progress{0};
    Bool m_inited{false};
    std::thread m_remoteLogThread{};
    std::atomic<Bool> m_readingLog{false};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

namespace bosch
{
namespace bsw
{
namespace ucm
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
DataMgr::DataMgr(swupdate::log::Logger::Ptr logger, swupdate::per::Persistence::Ptr persist) noexcept
    : m_logger(std::move(logger))
    , m_persist(std::move(persist))
{
}

swupdate::com::UpgradeResultType DataMgr::getUpgradeResult() const
{
    return m_upgradeResult;
}

void DataMgr::setUpgradeResult(swupdate::com::UpgradeResultType result)
{
    m_upgradeResult = result;
    //OtaPersistence::setUcmState(m_persist, static_cast<OtaPersistence::UCM_State>(result));
    Log_Debug(m_logger) << "upgrade result: " << m_upgradeResult;
}

swupdate::com::ErrorCode DataMgr::getErrorCode() const
{
    return m_errorCode;
}

void DataMgr::setErrorCode(swupdate::com::ErrorCode errorCode)
{
    m_errorCode = errorCode;
    Log_Debug(m_logger) << "upgrade error code: " << m_errorCode;
}

Percent DataMgr::getProgress()
{
    const Lock lock(m_gate);
    Double progress = 0;
    for (auto& it : m_progressMap) {
        /* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
        /* PRQA S 3016 EOF #RB_DEVIATION_PJ-W3_qacpp_3016 */
        /* PRQA S 3131 EOF #RB_DEVIATION_PJ-W3_qacpp_3131 */
        progress += static_cast<Double>((it.second) * getStepWeight(it.first) / 100); /*PRQA S 3015 ++*/
    }
    return static_cast<Percent>(round(progress));
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
UInt8 DataMgr::getStepWeight(Step id)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    // a map to store the weight of each step in the upgrade process. The sum should be 100
    static Map<Step, Percent> stepWeightMap =
        {
            {Step::kUnknown, 0},
            {Step::kExtract, 10},
            {Step::kUcmInstall, 90},
        };
    const auto it = stepWeightMap.find(id);
    if (it == stepWeightMap.end()) {
        return 0;
    }
    return it->second;
}

void DataMgr::setProgress(Step step, Percent percent)
{
    {
        // release lock after this block
        const Lock lock(m_gate);
        m_progressMap[step] = static_cast<Percent>(percent > 100 ? 100 : percent);
    }
    {
        Log_Trace(m_logger) << "upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}

void DataMgr::reset()
{
    const Lock lock(m_gate);
    // reset progress
    for (auto& it : m_progressMap) {
        it.second = 0;
    }
}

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
                progressUpdated = (m_progress != progress);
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
    stopRemoteLogThread();

    Log_Info(m_paraRef.log) << "[Result]Deploy OK!";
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
        Log_Error(m_paraRef.log) << " beyond the available value, active: " << static_cast<UInt32>(active);
        return false;
    }

    if (bootChain == BootChainType::kSetActive) {
        toSetValue = (active == 0 ? BootChain_A : BootChain_B);
    }
    else if (bootChain == BootChainType::kSetInactive) {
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
        //OtaPersistence::setDeployChain(m_paraRef.persistence, static_cast<UInt16>(toSetValue));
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
    // return false when boot chain error, other cases only log warning
    ret = getActivateBootChain(active);
    if (ret) {
        UInt8 deployChain = 0;  //static_cast<UInt8>(OtaPersistence::getDeployChain(m_paraRef.persistence, BootChain_INVALID_ID));
        Log_Info(m_paraRef.log) << "active bootChain(" << static_cast<UInt32>(active) << ") " << (active == BootChain_A ? "A" : "B")
                                << " deployed bootChain(" << static_cast<UInt32>(deployChain) << ") " << (deployChain == BootChain_A ? "A" : "B");
        if (active != deployChain) {
            Log_Error(m_paraRef.log) << "exchange boot chain error";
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
    Log_Info(m_paraRef.log) << "clear flags";
    otaClearFlags();
    Log_Info(m_paraRef.log) << "clear flags end";
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

using namespace bosch::bsw::ucm;

char* progname;
void usage()
{
    printf("Usage: %s [-p zipPath]\n",
           progname);
    printf("-p: package zip path.\n");
    exit(-1);
}

int main(int argc, char* argv[])
{
    progname = basename(argv[0]);
    char zip_path[256] = {0};
    int c;
    if (argc < 2) {
        usage();
        return 0;
    }

    while ((c = getopt(argc, argv, "p:")) != -1) {
        switch (c) {
        case 'p':
            snprintf(zip_path, sizeof(zip_path), "%s", optarg);
            break;
        default:
            usage();
            break;
        }
    }
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    Logger::Ptr logger = Logger::get();
    logger->add(logChannel);
    logger->setLevel(LogLevel::LDebug);
    logger->setWriter(std::make_shared<AsyncLogWriter>());

    Persistence::Ptr araPersistence = std::make_shared<JsonPersistence>("./pkg.db");
    DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, araPersistence);
    ComponentParameterRef parameterRef(logger, araPersistence, dataMgr);

    DriveUpdate updater{parameterRef};

    updater.deploy(zip_path);

    return 0;
}
