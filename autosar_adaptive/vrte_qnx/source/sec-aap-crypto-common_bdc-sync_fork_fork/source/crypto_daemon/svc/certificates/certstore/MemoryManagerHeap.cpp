//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "MemoryManagerHeap.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
MemoryManagerHeap::~MemoryManagerHeap()
{
    while (m_allocatedMemory.begin() != m_allocatedMemory.end())
    {
        free(m_allocatedMemory.begin()->first);
        m_allocatedMemory.erase(m_allocatedMemory.begin());
    }
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto MemoryManagerHeap::allocateMemory(size_t requiredSize) -> MemoryHandleType
{
    std::lock_guard<std::mutex> lock{m_mutex};

    LOG_DEBUG << "Allocating memory of size: " << requiredSize;
    IMemoryManager::MemoryHandleType newMemHandle{malloc(requiredSize)};

    if (newMemHandle != nullptr)
    {
        m_allocatedMemory.emplace(newMemHandle, requiredSize);
    }
    else
    {
        LOG_ERROR << "Could not allocate memory of size: " << requiredSize;
    }
    return newMemHandle;
}

void MemoryManagerHeap::freeMemory(MemoryHandleType target)
{
    std::lock_guard<std::mutex> lock{m_mutex};

    LOG_DEBUG << "Freeing memory of at address: " << target;
	m_allocatedMemory.erase(target);   //SEM: Moved to before free() to avoid compiler warning about potential use after free (all 'erase' does is remove it from allocated memory map so it was safe, but...)
    free(target);
    /* m_allocatedMemory.erase(target);   */
}

size_t MemoryManagerHeap::getSizeOfMemHandle(MemoryHandleType target) const
{
    std::lock_guard<std::mutex> lock{m_mutex};

    size_t size{0U};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundElement = m_allocatedMemory.find(target);
    if (foundElement != m_allocatedMemory.end())
    {
        size = foundElement->second;
    }
    else
    {
        LOG_ERROR << "No entry in allocated memory map for: " << target;
    }

    return size;
}

} // namespace ksp
} // namespace crypto
} // namespace svc
