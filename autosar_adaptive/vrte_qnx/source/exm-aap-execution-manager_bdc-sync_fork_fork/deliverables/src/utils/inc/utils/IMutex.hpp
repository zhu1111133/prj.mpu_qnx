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

/// @file        IMutex.hpp
/// @brief       Interface for Mutex
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Yohan Pistor

#ifndef UTILS_IMUTEX_HPP_
#define UTILS_IMUTEX_HPP_

#include "utils/StdReturnType.hpp"

namespace exm
{
namespace utils
{
///@brief Interface for Mutex
class IMutex
{
public:
    /// Lock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Lock() = 0;

    /// Try to lock the Mutex
    /// Returns an error if mutex is already locked.
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    /// @retval  INVALID_STATE = mutex is already locked
    virtual StdReturnType TryLock() = 0;

    /// Unlock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Unlock() = 0;

    /// @brief      destructor
    virtual ~IMutex() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.
};
} // namespace utils
} // namespace exm

#endif // _IMUTEX_HPP_
