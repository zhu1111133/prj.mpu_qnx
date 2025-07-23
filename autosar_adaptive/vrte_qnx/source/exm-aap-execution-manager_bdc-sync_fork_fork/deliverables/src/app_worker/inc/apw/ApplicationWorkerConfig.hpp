//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file        ApplicationWorkerConfig.hpp
/// @brief       ApplicationWorker configuration
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef APPLICATIONWORKERCONFIG_HPP_
#define APPLICATIONWORKERCONFIG_HPP_

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace apw
{
static constexpr uint32_t MAX_APP_WORKER_REQUESTS =
        utils::PROCESS_MAX * 2U;///< Max number of supported worker requests
                                ///< It is necessary to keep the instance of ApplicationWorkerRequests (Max. number of MAX_PROCESS)
                                ///< that requested by StartCheckingForUnexpectedTermination while process running.
                                ///< Additionally, need to obtain instance of ApplicationWorkerRequests when termination of the process
                                ///< that requested by ApplicationWorker::StopAppInst.
                                ///< Therefore The maximum number of WorkerRequests that ExM may use is utils::MAX_PROCESS * 2.
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t WAIT_FOR_NEW_DATA_TIMEOUT =
        utils::SYSCALL_TIMEOUT; ///< Timeout value of the NotificationChannel read, in millisecond

} // namespace apw
} // namespace exm

#endif // APPLICATIONLAUNCHER_HPP_
