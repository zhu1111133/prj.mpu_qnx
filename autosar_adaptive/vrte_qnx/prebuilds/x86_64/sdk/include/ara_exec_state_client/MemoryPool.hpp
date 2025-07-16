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
/// @file      MemoryPool.hpp
/// @brief     Implementation of ExecStateClientMemoryPool
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef ARA_EXEC_STATE_CLIENT_MEMORYPOOL_H_
#define ARA_EXEC_STATE_CLIENT_MEMORYPOOL_H_

#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "utils/NoisyResource.hpp"
namespace ara
{
namespace exec
{
class StateClientTag
{
};

/// Type alias for exm-stateclient library GlobalSafeMemoryPool
using ExecStateClientMemoryPool = ara::core::pmr::GlobalSafeMemoryPool<StateClientTag>;

/// @brief Initialize the ExecStateClientMemoryPool
inline void InitAraExecStateClientMemoryPool()
{
    if (!ExecStateClientMemoryPool::get().is_initialized())
    {
        const std::size_t memoryPoolCapacity{static_cast<size_t>(2U) * static_cast<size_t>(1024U) * static_cast<size_t>(1024U)}; // 2 MB size
        ExecStateClientMemoryPool::get().initialize(memoryPoolCapacity);

        /// TO BE LATER ENABLED ONLY FOR EXM DEBUG/DEVELOPMENT
        // Create a default instantiated noisy_resource that will be used as the default memory_resource for the PROCESS in which it runs
        // (not only this library)
        /// ara::core::pmr::create_default_memory_resource<exm::utils::NoisyResource>();
    }
}

/// @brief Deinitialize the ExecStateClientMemoryPool
inline void DeInitAraExecStateClientMemoryPool()
{
    if (ExecStateClientMemoryPool::get().is_initialized())
    {
        ExecStateClientMemoryPool::get().deinitialize();

        /// TO BE LATER ENABLED ONLY FOR EXM DEBUG/DEVELOPMENT
        // Always call destroy_default_memory_resource afterwards
        // Make sure that all memory has been deallocated before destroying the resource
        /// ara::core::pmr::destroy_default_memory_resource();
    }
}

} // namespace exec
} // namespace ara

#endif // MEMORYPOOL_H_
