//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_MANAGER_H_
#define BOSCH_VRTE_LOG_CORE_LOG_MANAGER_H_

#include "core/log_config_flatcfg.h"
#include "core/log_manager_base.h"

#ifndef CONFIG_LOGMANAGER_MOCK
using bosch::vrte::log::core::LogConfigFlatcfg;
typedef bosch::vrte::log::core::LogConfigFlatcfg LogManagerLogConfig;
#else
using namespace bosch::vrte::log;
#include "core/mocks/i_log_config_mock.h"
typedef bosch::vrte::log::LogConfigMock LogManagerLogConfig;  // TODO: dumm but should work
#endif  // CONFIG_LOGMANAGER_MOCK

namespace bosch {
namespace vrte {
namespace log {

using LogManager = LogManagerBase<LogManagerLogConfig>;

LogManager& GetLogManager();

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MANAGER_H_
