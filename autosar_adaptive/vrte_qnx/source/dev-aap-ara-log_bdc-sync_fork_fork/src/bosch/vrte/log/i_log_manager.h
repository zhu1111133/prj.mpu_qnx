//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_LOG_I_LOG_MANAGER_H_
#define BOSCH_VRTE_LOG_I_LOG_MANAGER_H_

#include <cstdint>

#include "ara/log/common.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief LogManager interface
class ILogManager {
   public:
    ILogManager() = default;
    
    ILogManager(ILogManager const&) = delete; 
    
    ILogManager(ILogManager&&) = delete;
    
    virtual ~ILogManager() = default;

    ILogManager& operator=(ILogManager const&) = delete; 
    
    ILogManager& operator=(ILogManager&&) = delete; 
    
    /// Change LogLevel of a LogChannel identified by id
    virtual void LogLevelChangedCb(const char* context_id, std::uint8_t log_level, std::uint8_t trace_status) = 0;

    /// Change LogLevel of a LogChannel identified by pos
    virtual void LogLevelChange(std::int32_t log_level_pos, std::uint8_t log_level, std::uint8_t trace_status) = 0;

    /// Change LogState
    virtual void LogStateChange(ara::log::ClientState state) = 0;

    /// Continuation of Initialize inside the consumer thread context
    virtual void SecondInit() = 0;

    /// Continuation of Deinitialize inside the consumer thread context
    virtual void SecondDeinit() = 0;

    /// Set Connection State Handler
    virtual void SetConnectionStateHandler(ara::log::ConnectionStateHandler callback) = 0;

    /// Invoke Connection State Handler
    virtual void FireConnectionStateHandler() = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_MANAGER_H_
