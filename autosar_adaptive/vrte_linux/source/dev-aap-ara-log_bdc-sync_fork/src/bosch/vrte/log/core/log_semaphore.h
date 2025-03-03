//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_semaphore.h
/// @brief    LogSemaphore class
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_SEMAPHORE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_SEMAPHORE_H_

#include <semaphore.h>

#include "core/log_lockable.h"
#include "core/log_unlockable.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogSemaphore class
/// @brief Notify new log message data availability in Ring buffer from main to consumer thread
class LogSemaphore final : public ILogLockable, public ILogUnlockable {
   public:
    /// @brief Creates a @c LogSemaphore object
    LogSemaphore();

    LogSemaphore(const LogSemaphore&) = delete;
    LogSemaphore& operator=(const LogSemaphore&) = delete;
    LogSemaphore(LogSemaphore&&) = default;
    LogSemaphore& operator=(LogSemaphore&&) = default;
    ~LogSemaphore() override;

    /// @brief Lock semaphore
    void lock() noexcept override;

    /// @brief Unlock semaphore
    void unlock() noexcept override;

    /// @brief Get semaphore value
    int get_value() noexcept override;

   private:
    sem_t sem_;
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_SEMAPHORE_H_
