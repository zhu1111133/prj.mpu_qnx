//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_lockable.h
/// @brief    LogLockable interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_LOCKABLE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_LOCKABLE_H_

class ILogLockable {
   public:
    ILogLockable() = default;
    ILogLockable(ILogLockable const& ) = delete; 
    ILogLockable(ILogLockable&& ) = delete;
    virtual ~ILogLockable() = default;
    ILogLockable& operator=(ILogLockable const& ) = delete; 
    ILogLockable& operator=(ILogLockable&& ) = delete; 
    /// @brief Lock this instance
    virtual void lock() noexcept = 0;
};

#endif  // BOSCH_VRTE_LOG_CORE_LOG_LOCKABLE_H_
