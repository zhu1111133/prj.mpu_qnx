#include "MemoryManagerHeap.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
MemoryManagerHeap::~MemoryManagerHeap()
{
    while (m_allocatedMemory.begin() != m_allocatedMemory.end())
    {
        free(m_allocatedMemory.begin()->first);
        m_allocatedMemory.erase(m_allocatedMemory.begin());
    }
}

auto MemoryManagerHeap::allocateMemory(size_t requiredSize) -> MemoryHandleType
{
    std::lock_guard<std::mutex> lock(m_mutex);

    CLOG_INFO("Allocating memory of size: %zu", requiredSize);
    IMemoryManager::MemoryHandleType newMemHandle = malloc(requiredSize);

    if (newMemHandle != nullptr)
    {
        m_allocatedMemory.emplace(newMemHandle, requiredSize);
    }
    else
    {
        CLOG_ERROR("Could not allocate memory of size: %zu", requiredSize);
    }
    return newMemHandle;
}

void MemoryManagerHeap::freeMemory(MemoryHandleType target)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    CLOG_INFO("Freeing memory of at address: %p", target);

    free(target);
    m_allocatedMemory.erase(target);
}

size_t MemoryManagerHeap::getSizeOfMemHandle(MemoryHandleType target) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    size_t size = 0U;
    auto foundElement = m_allocatedMemory.find(target);
    if (foundElement != m_allocatedMemory.end())
    {
        size = foundElement->second;
    }
    else
    {
        CLOG_ERROR("No entry in allocated memory map for: %p", target);
    }

    return size;
}

} // namespace keystore
} // namespace crypto
} // namespace svc
