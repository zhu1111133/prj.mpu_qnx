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
/// @file     log_unlockable.h
/// @brief    LogUnlockable interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_UNLOCKABLE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_UNLOCKABLE_H_

class ILogUnlockable {
   public:
    ILogUnlockable() = default; 
    ILogUnlockable(ILogUnlockable const& ) = delete; 
    ILogUnlockable(ILogUnlockable&& ) = delete;
    virtual ~ILogUnlockable() = default;
    ILogUnlockable& operator=(ILogUnlockable const& ) = delete; 
    ILogUnlockable& operator=(ILogUnlockable&& ) = delete; 
    /// @brief Unlock this instance
    virtual void unlock() noexcept = 0;
    /// @brief Obtain the current value of this instance
    virtual int get_value() noexcept = 0;
};

#endif  // BOSCH_VRTE_LOG_CORE_LOG_UNLOCKABLE_H_
