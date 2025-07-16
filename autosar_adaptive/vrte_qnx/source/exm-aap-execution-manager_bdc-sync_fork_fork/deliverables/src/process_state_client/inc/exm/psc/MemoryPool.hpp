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
/// @brief     Implementation of PscMemoryPool
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef PSC_MEMORYPOOL_H_
#define PSC_MEMORYPOOL_H_

#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "utils/NoisyResource.hpp"
namespace exm
{
namespace psc
{

class PscTag
{
};

/// Type alias for exm-processstate-client library GlobalSafeMemoryPool
using PscMemoryPool = ara::core::pmr::GlobalSafeMemoryPool<PscTag>;

/// @brief Initialize the PscMemoryPool
inline void InitPscMemoryPool()
{
    const std::size_t memoryPoolCapacity{static_cast<size_t>(2 * 1024U * 1024U)}; // 1 MB size

    if (!PscMemoryPool::get().is_initialized())
    {
        PscMemoryPool::get().initialize(memoryPoolCapacity);

        /// TO BE LATER ENABLED ONLY FOR EXM DEBUG/DEVELOPMENT
        // Create a default instantiated noisy_resource that will be used as the default memory_resource for the PROCESS in which it runs
        // (not only this library)
        // ara::core::pmr::create_default_memory_resource<exm::utils::NoisyResource>();
    }
}

/// @brief Deinitialize the PscMemoryPool
inline void DeInitPscMemoryPool()
{
    if (PscMemoryPool::get().is_initialized())
    {
        PscMemoryPool::get().deinitialize();

        /// TO BE LATER ENABLED ONLY FOR EXM DEBUG/DEVELOPMENT
        // Always call destroy_default_memory_resource afterwards
        // Make sure that all memory has been deallocated before destroying the resource
        // ara::core::pmr::destroy_default_memory_resource();
    }
}

} // namespace psc
} // namespace exm

#endif // MEMORYPOOL_H_
