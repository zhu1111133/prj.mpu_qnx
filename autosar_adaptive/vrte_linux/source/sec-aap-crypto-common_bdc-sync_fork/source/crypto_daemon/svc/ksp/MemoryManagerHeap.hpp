#ifndef MEMORYMANAGER_HEAP_HPP
#define MEMORYMANAGER_HEAP_HPP

#include "IMemoryManager.hpp"
#include "ara/core/map.h"

#include <mutex>

namespace svc
{
namespace crypto
{
namespace keystore
{

class MemoryManagerHeap : public IMemoryManager
{
public:
    MemoryManagerHeap() = default;
    ~MemoryManagerHeap() override;
    MemoryHandleType allocateMemory(size_t requiredSize) override;
    void freeMemory(MemoryHandleType target) override;
    size_t getSizeOfMemHandle(MemoryHandleType target) const override;

    MemoryManagerHeap(const MemoryManagerHeap&) = delete;
    MemoryManagerHeap& operator=(const MemoryManagerHeap&) = delete;
    MemoryManagerHeap(MemoryManagerHeap&&) = delete;
    MemoryManagerHeap& operator=(MemoryManagerHeap&&) = delete;

private:
    ara::core::Map<MemoryHandleType, std::size_t> m_allocatedMemory;

    mutable std::mutex m_mutex;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
