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
/// @file      DaemonMemoryPool.cpp
/// @brief     GlobalSafeMemoryPool to be used for exm-daemon
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#include "utils/DaemonMemoryPool.hpp"
#include "utils/NoisyResource.hpp"
namespace exm
{
namespace utils
{

void InitDaemonMemoryPool()
{
    printf("exm-daemon: DaemonMemoryPool init called. \n");
    if (!DaemonMemoryPool::get().is_initialized())
    {
        const std::size_t memoryPoolCapacity{static_cast<size_t>(2U) * static_cast<size_t>(1024U) * static_cast<size_t>(1024U)}; // 2 MB size
        DaemonMemoryPool::get().initialize(memoryPoolCapacity);
        // Create a default instantiated noisy_resource that will be used as the default memory_resource
        ara::core::pmr::create_default_memory_resource<exm::utils::NoisyResource>();
        printf("exm-daemon: DaemonMemoryPool init done. \n");
    }
}

void DeInitDaemonMemoryPool()
{
    printf("exm-daemon: DaemonMemoryPool deinit called. \n");
    if (DaemonMemoryPool::get().is_initialized())
    {
        DaemonMemoryPool::get().deinitialize();

        // Always call destroy_default_memory_resource afterwards
        // Make sure that all memory has been deallocated before destroying the resource
        ara::core::pmr::destroy_default_memory_resource();
        printf("exm-daemon: DaemonMemoryPool deinit done. \n");
    }
}

} // namespace utils
} // namespace exm
