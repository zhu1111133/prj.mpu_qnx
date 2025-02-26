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
//
/// @file     ar2111_log_factory.h
/// @brief    AR-21-11 Log factory
//=============================================================================

#ifndef BOSCH_VRTE_LOG_INTERFACE_LOG_FACTORY_H_
#define BOSCH_VRTE_LOG_INTERFACE_LOG_FACTORY_H_

#include <memory>

#include "./i_log_factory.h"

namespace bosch {
namespace vrte {
namespace log {

class AR2111LogFactory : public ILogFactory {
   public:
    std::unique_ptr<ILogger> CreateLogger(ILogChannel *log_channel) override;

    ara::log::LogStream CreateLogStream(ILogChannel *log_channel, ara::log::LogLevel log_level) override;

    std::unique_ptr<ILogChannel> CreateLogChannel(ara::core::StringView id, ara::core::StringView description,
                                                  const ara::log::LogChannelLevel channel_levels) override;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_INTERFACE_LOG_FACTORY_H_
