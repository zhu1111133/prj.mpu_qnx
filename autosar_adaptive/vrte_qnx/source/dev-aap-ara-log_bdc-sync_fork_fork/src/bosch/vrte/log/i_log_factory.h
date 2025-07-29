//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file     i_log_factory.h
/// @brief    Log factory interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_I_LOG_FACTORY_H_
#define BOSCH_VRTE_LOG_I_LOG_FACTORY_H_

#include <memory>
#include <string>

#include "ara/core/string_view.h"
#include "ara/log/common.h"
#include "ara/log/log_stream.h"
#include "i_log_channel.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogger;

class ILogFactory : public std::enable_shared_from_this<ILogFactory> {
   public:
    ILogFactory() = default;

    ILogFactory(ILogFactory  const&) = delete; 
    
    ILogFactory(ILogFactory&&) = delete;

    virtual ~ILogFactory() = default;
   
    ILogFactory& operator=(ILogFactory const&) = delete; 
    
    ILogFactory& operator=(ILogFactory &&) = delete; 
    
    /// @brief Create Logger
    /// Designed to be stored on heap and owned by a LogChannel instance
    /// Will be returned by ara::core::CreateLogger with a downcast.
    virtual std::unique_ptr<ILogger> CreateLogger(ILogChannel *log_channel) = 0;

    /// @brief Create LogStream to be stored on the stack
    virtual ara::log::LogStream CreateLogStream(ILogChannel *log_channel, ara::log::LogLevel log_level) = 0;

    virtual std::unique_ptr<ILogChannel> CreateLogChannel(ara::core::StringView id, ara::core::StringView description,
                                                          const ara::log::LogChannelLevel channel_levels) = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_FACTORY_H_
