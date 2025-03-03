//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"

#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/supervision/Alive.hpp"
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "bosch/vrte/saf/supervision/Logical.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "flatcfg/flatcfg.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

/* RULECHECKER_comment(0, 6, check_expensive_to_copy_in_parameter, "Move only types cannot be passed by const ref",
   true_no_defect) */
/* RULECHECKER_comment(0, 4, check_incomplete_data_member_construction, "Default constructor is used for\
 processStateReader.", true_no_defect) */
PhmDaemon::PhmDaemon(bosch::vrte::saf::timers::OsClockInterface& f_osClock, logging::PhmLogger& f_logger_r,
                     std::unique_ptr<watchdog::IWatchdogIf> f_watchdog) :
    osClock{f_osClock}, cycleTimer{&osClock}, logger_r{f_logger_r}, swClusterHandlers{}, watchdog(std::move(f_watchdog))
{
    static_cast<void>(f_osClock);
}

void PhmDaemon::performCyclicTriggers(void)
{
    bool isCriticalFailure{false};

    timers::NanoSecondType syncTimestamp{timers::OsClock::getMonotonicSystemClock()};
    if (syncTimestamp == 0U)
    {
        // No valid time value, use max value for synchronization
        // All received data will be considered.
        syncTimestamp = UINT64_MAX;
    }

    isCriticalFailure = (!processStateReader.distributeChanges(syncTimestamp));

    if (!isCriticalFailure)
    {
        for (auto& phmHandler : swClusterHandlers)
        {
            phmHandler.performCyclicTriggers(syncTimestamp);
            isCriticalFailure = isCriticalFailure || phmHandler.hasRecoveryNotificationTimeout();
        }
    }

    // watchdog is fired iff:
    //  * A timeout occurs for any RecoveryNotification sent to SM
    //  * Global Supervision reached status GLOBAL_STATUS_STOPPED for a supervision of SM or EM. In this case the
    //  recovery notification goes directly to timeout state
    // else:
    //  * watchdog is serviced
    if (!isCriticalFailure)
    {
        watchdog->serviceWatchdog();
    }
    else
    {
        watchdog->fireWatchdogReaction();
    }
}

bool PhmDaemon::construct(const factory::MachineConfigFactory::SupervisionBufferConfig& f_bufferConfig_r) noexcept(
    false)
{
    bool isSuccess{processStateReader.init()};

    if (isSuccess)
    {
        flatcfg::FlatCfg flatCfgPhm{flatbuffers::vrte::PHM{}};
        ara::core::Result<ara::core::Vector<ara::core::String>> listSwClustersPhm{flatCfgPhm.getSwClusterList()};

        if (!listSwClustersPhm.HasValue())
        {
            logger_r.LogError()
                << "Phm Daemon: retrieving the list of PHM software cluster configurations failed with error:"
                << listSwClustersPhm.Error().Message();
            isSuccess = false;
        }
        else
        {
            if (listSwClustersPhm.Value().size() == 0U)
            {
                logger_r.LogWarn() << "Phm Daemon: is starting without any software cluster configurations!";
            }

            // Reserve the vector swClusterHandlers obtained from flatcfg before constructing the SwClusters
            swClusterHandlers.reserve(listSwClustersPhm.Value().size());

            for (auto strSwClusterName : listSwClustersPhm.Value())
            {
                swClusterHandlers.emplace_back(strSwClusterName);
                isSuccess = swClusterHandlers.back().constructWorkers(flatCfgPhm, processStateReader, f_bufferConfig_r);
                if (!isSuccess)
                {
                    logger_r.LogError() << "Phm Daemon: failed to create worker objects for swclusterhandler:"
                                        << strSwClusterName;
                    break;
                }
            }
        }
    }
    return isSuccess;
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
