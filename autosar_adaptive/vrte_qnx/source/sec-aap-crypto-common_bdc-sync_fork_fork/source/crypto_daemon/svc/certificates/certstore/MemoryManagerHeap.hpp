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

#ifndef MEMORYMANAGER_HEAP_HPP
#define MEMORYMANAGER_HEAP_HPP

#include "IMemoryManager.hpp"
#include "ara/core/map.h"

#include <mutex>

namespace svc
{
namespace crypto
{
namespace certstore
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

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
