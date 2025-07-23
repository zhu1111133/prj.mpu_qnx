/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_SLOT_ALLOCATOR_HPP
#define CRYPTO_API_INC_SLOT_ALLOCATOR_HPP

#include <cstddef>
#include <mutex>

#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoLog.hpp"
#include "ObjectLimits.hpp"
#include "ara/core/array.h"

namespace ara
{
namespace crypto
{
template<size_t SlotSize, size_t SlotCount>
class SlotAllocator final
{
public:
    /// Initialize the allocator with the memory it has to perform allocations/deallocations
    /// @param[in] mem pointer to the start of the memory region
    /// @param[in] size size of the memory region in bytes
    bool Init(void* mem, const size_t size)
    {
        if (mem == nullptr)
        {
            printf("libcrypto_api: SlotAllocator::Init(): error: mem is null\n");
            return false;
        }

        if (size < GetSize())
        {
            printf(
                "libcrypto_api: SlotAllocator::Init(): error: size=%zu < (SlotSize * "
                "SlotCount)=%zu\n",
                size,
                GetSize());
            return false;
        }

        mMemChunk = mem;

        for (size_t i{0U}; i < SlotCount; ++i)
        {
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:TRUE] cannot avoid pointer arithmetic
            mSlots[i].ptr = static_cast<uint8_t*>(mMemChunk) + (i * SlotSize);
            // clang-format on
        }

        return true;
    }

    /// Find a free slot, mark it as used and return it
    void* Alloc(size_t count)
    {
        if (count > SlotSize)
        {
            LOG_ERROR << "count is > SlotSize:" << count << SlotSize;
            return nullptr;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] used to lock/unlock mutex - PWI #61941
        std::lock_guard<std::mutex> l{mSlotsMtx};
        for (auto& slot: mSlots)
        {
            if (!slot.used)
            {
                slot.used = true;
                return slot.ptr;
            }
        }
        LOG_ERROR << "no free slot found";
        return nullptr;
    }

    /// Find the slot for the given pointer and mark it as unused if found
    void Free(void* ptr)
    {
        // coverity[autosar_cpp14_m0_1_9_violation] used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] used to lock/unlock mutex - PWI #61941
        std::lock_guard<std::mutex> l{mSlotsMtx};
        for (auto& slot: mSlots)
        {
            if (slot.ptr == ptr)
            {
                slot.used = false;
                return;
            }
        }
        LOG_ERROR << "no slot found for given address:" << ptr;
    }

    /// Get total memory size managed by the allocator
    std::size_t GetSize()
    {
        return (SlotCount * SlotSize);
    }

    /// Get slot size
    std::size_t GetSlotSize()
    {
        return SlotSize;
    }

    /// Get slot count
    std::size_t GetSlotCount()
    {
        return SlotCount;
    }

    /// Chunk of memory
    void* mMemChunk{nullptr};

    struct Slot
    {
        /// Pointer to start of slot
        void* ptr{nullptr};

        /// Used or not
        bool used{false};
    };

    /// Mutex which guards the array of memory slot
    std::mutex mSlotsMtx{};

    /// List of memory slots
    core::Array<Slot, SlotCount> mSlots{};
};

} // namespace crypto
} // namespace ara

#endif
