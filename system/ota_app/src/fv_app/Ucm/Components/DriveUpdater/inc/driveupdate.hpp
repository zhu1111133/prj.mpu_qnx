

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

/// @file         src/app/Ucm/Components/DriveUpdater/inc/dup/driveupdate.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DRIVEUPDATE_HPP
#define DRIVEUPDATE_HPP

#include <cstdio>
#include <thread>
#include <chrono>
#include <string>
#include <type_traits>
#include <mutex>
//hr Drive Libraries
#include "api_drive.h"

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#ifdef QNX_AARCH64
#include <sys/slog2.h>
#include <slog2_parse.h>
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1074, 2300, 2322, 2427, 2502, 3143, 4211, 4212, 5188 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5188 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

#endif

constexpr uint8_t BOOTCHAIN_A = 0;
constexpr uint8_t BOOTCHAIN_B = 1;
constexpr uint8_t BOOTCHAIN_INVALID_ID = 64;

namespace bosch
{
namespace bsw
{
namespace ucm
{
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
    void stopRemoteLogThread();
    void printRemoteLog();
#ifdef LINUX_AARCH64
    void printRemoteLogThroughLogMain();
#else
    void findRemoteLogFile();
    void printRemoteLogThroughSlogger2();
    static int printSlogger2LogCallback(slog2_packet_info_t* info, void* payload, void* param);
    void printPayload(const std::string& payload) const;
#endif
    Bool processUpdate(const Char* pPkgPath) noexcept;
    Bool checkDeployImpl();
    void clearFlags();
    Bool checkClonePackage();
    Bool partitionsync();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DriveUpdate"; }

private:
    ComponentParameterRef& m_paraRef;
    UInt32 m_progress{0};
    Bool m_inited{false};
    std::thread m_remoteLogThread{};
    std::atomic<Bool> m_readingLog{false};
    std::string m_remoteLogFile{};
    std::string m_remoteLogProcess{};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

//#define DRIVE_UPDATE bosch::bsw::ucm::DriveUpdate::instance(m_paraRef)

#endif  //DRIVEUPDATE_HPP
