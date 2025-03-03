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
//
/// @file      DaemonMemoryPool.hpp
/// @brief     GlobalSafeMemoryPool to be used for exm-daemon
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef INC_UTILS_DAEMON_MEMORY_POOL_HPP
#define INC_UTILS_DAEMON_MEMORY_POOL_HPP

#include "ara/core/pmr/safe_memory_resource.h"


namespace exm
{
namespace utils
{

class DaemonMemoryPoolTag
{
};

/// @brief GlobalSafeMemoryPool to be used for exm-daemon
using DaemonMemoryPool = ara::core::pmr::GlobalSafeMemoryPool<DaemonMemoryPoolTag>;

/// @brief Initialize the DaemonMemoryPool
void InitDaemonMemoryPool();

/// @brief Deinitialize the DaemonMemoryPool
void DeInitDaemonMemoryPool();

} // namespace utils
} // namespace exm

#endif
