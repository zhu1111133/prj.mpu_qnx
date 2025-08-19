//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>

int main() {
    ara::core::Initialize();

    ara::log::Logger &logger = ara::log::CreateLogger("CHNG", "DisableLogging_CT", ara::log::LogLevel::kInfo);
    logger.LogWarn() << "This log message should be discarded";

    if (!logger.IsEnabled(ara::log::LogLevel::kVerbose)) {
        std::cout
            << "DisableLogging_CT: Logging is disabled, disablelogging is read from flatcfg config successfully\n";
    }

    ara::core::Deinitialize();
    return 0;
}
