//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LOAN_SAMPLEPOOL_HPP
#define PIPC_LOAN_SAMPLEPOOL_HPP

#include "AdjustStride.hpp"
#include "SamplePtr.hpp"
#include "pipc/Config.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/queue/MpMcQueue.hpp"
#include "pipc/shmem/Mapping.hpp"

namespace pipc
{
namespace loan
{
/**
 * @brief Memory Pool for loaned samples.
 *
 * A SamplePool is similar to an ObjectPool in its semantics,
 * but it serves different purposes:
 *
 * It consists of storage memory for the samples, which lies in shared memory
 * to be available for subscribers to read from. A free list of indices allows
 * O(1) allocation and deallocation of samples, but it is in private memory of
 * the creditor and managed exclusively by it.
 *
 * It returns SamplePtrs with a Sample Id upon allocation. This ID
 * corresponds to the storage slot of the sample, which can be used to get the
 * effective address of it in memory (and its associated loan entry).
 *
 * A stride can be provided in the constructor indicating how many bytes the type T
 * occupies between each storage slot.
 * If no stride is given, sizeof(T) is used as the stride value aligned with alignof(T).
 *
 * When specifying a stride other than the implicit sizeof(T),
 * the intended use case is to have something similar to
 * a bounded array of variable size that extends beyond its sizeof(T) limits by overwriting
 * subsequent memory to its own object footprint in memory:
 *
 * template<U>
 * struct BoundedArray {
 *
 *     BoundedArray(size_t size)
 *     ...
 *
 *     size_t length;
 *     uint8_t data[sizeof(U)*16];
 * }
 *
 * The bounded array could be used as BoundedArray(sizeof(U)*128) with writing data way beyond
 * the byte array 'data' in memory presumably on a shared memory page.
 *
 * This class ensures that at least the type T (such as T=BoundedArray) uses a stride
 * that is a multiple of alignof(T) (in example alignof(BoundedArray)) and so each storage
 * slot address satisfies the alignment requirement of T (such as T=BoundedArray), i.e. the storage slot
 * address is a multiple of alignof(T).
 *
 * If the stride given in the constructor of this class is not a multiple of alignof(T), the stride is
 * rounded up to the next multiple of alignof(T) and a debug message is issues that
 * the stride given in the constructor was overwritten by this class.
 *
 * Similarly, if a stride smaller than sizeof(T) is given in the constructor, the stride is set to at
 * least sizeof(T) by the SamplePool class and a debug message is issued that the stride value was overwritten
 * by this class.
 *
 * @remark
 * Thread safety: Depends on the FIFO used for the SamplePool.
 * Per default MPSC, which allows single context allocations and concurrent
 * deallocations.
 *
 * @todo
 * As of now the shared memory is directly created by the publisher and
 * accessible by using a path name. This will need to be taken over by a daemon
 * if we want to restrict read access later.
 *
 * @todo
 * Check MPMC stack vs. FIFO.
 */
template<typename T, size_t NMaxSlots>
class SamplePool final
{
    using Deleter = typename SamplePtr<T>::deleter_type;
    using Fifo    = queue::MpMcQueue<SampleId, NMaxSlots>;

    /**
     * @brief Assert if the sample type is polymorphic (= uses a vtable).
     *
     * The samples are located in shared memory, so the use of sample classes
     * with vtables would point to a different memory location in another proc.
     * This assertion ensures that such a problem shows up on compile time.
     */
    static_assert(!std::is_polymorphic<T>::value, "Polymorphic sample types are not supported.");

public:
    /** @brief Constructor with an optional stride. */
    SamplePool(size_t size, size_t stride = sizeof(T))
        : freeList_(size), stride_(adjustStride<T>(stride)), sampleSlots_(size)
    {
    }

    /** @brief RAII-create a sample pool for the given path name. */
    SamplePool(utils::StringView path, size_t size, size_t stride = sizeof(T)) : SamplePool(size, stride)
    {
        setPath(path);
    }

    /** @brief Set the path of the SamplePool. */
    void setPath(utils::StringView path)
    {
        auto ret = sampleStorage_.setName(path);
        if (ret != ReturnCode::kOk)
        {
            PIPC_LOG_ERROR() << "SamplePool: Could not set path to samplePool: " << path
                             << ", error: " << ToString(ret);
        }
    }

    /** @brief Create the SamplePool in shmem. */
    void create(mode_t mode)
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        auto ret = sampleStorage_.create(psx::GetOflag<T>(), mode, stride_ * sampleSlots_);
        // clang-format on
        if (ret == ReturnCode::kOk)
        {
            for (SampleId i = 0U; i < sampleSlots_; i++)
            {
                // create or open is only be called once, so the call allways succeeds
                static_cast<void>(freeList_.try_push(i));
            }
        }
        else
        {
            PIPC_LOG_ERROR() << "SamplePool: Could not create " << sampleStorage_.getName()
                             << ", error: " << ToString(ret);
        }
    }

    /** @brief Open an existing SamplePool in shmem. */
    void open()
    {
        PIPC_LOG_VERBOSE() << "Opening sample pool at path" << sampleStorage_.getName()
                           << ", size "
                           // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
                           << stride_ * sampleSlots_ ;
        // clang-format on

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        auto ret = sampleStorage_.open(psx::GetOflag<T>(), stride_ * sampleSlots_);
        // clang-format on
        if (ret == ReturnCode::kOk)
        {
            for (SampleId i = 0U; i < sampleSlots_; i++)
            {
                // create or open is only be called once, so the call always succeeds
                static_cast<void>(freeList_.try_push(i));
            }
        }
        else
        {
            PIPC_LOG_ERROR() << "SamplePool: Could not open " << sampleStorage_.getName()
                             << ", error: " << ToString(ret);
        }
    }

    /** @brief Allocate a sample and return a pointer to it. */
    template<typename... Args>
    SamplePtr<T> allocate(Args&&... args)
    {
        SampleId sampleId;
        auto ret = freeList_.try_pop(sampleId);
        // We still have a slot
        if (ret == ReturnCode::kOk)
        {
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast and check_reinterpret_cast_extended below:
            By means of an mmap() call, a typed memory was created in the sampleStorage object, which is represented by
            a void*. This memory can be accessed via the get() method, where samples have been stored. The type T
            represents a generic sample type, e.g. a DataContainer< ... >. idx * stride_ calculates the address in the
            memory at which the sample to be accessed is stored. The variable stride_ contains the "aligned" size of the
            type T. The correct alignment is calculated in the method adjustStride(), whereby no errors occur.
            */
            // clang-format off
            /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "A newly calculated sample address can be accessed as type T. See rationale.", true) */
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "A newly calculated sample address can be accessed as type T. See rationale.", true) */
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around and data loss because there is no case the arg is over the max of size_t.
            T* ptr = reinterpret_cast<T*>(reinterpret_cast<size_t>(sampleStorage_.get()) + sampleId * stride_);
            // clang-format on
            new (ptr) T(std::forward<Args>(args)...);
            return SamplePtr<T>{ptr,
                                Deleter{Deleter::Command::template create<decltype(&Fifo::Try_push), &Fifo::Try_push>(
                                            freeList_),
                                        sampleId}};
        }
        // No samples available
        else
        {
            return SamplePtr<T>{};
        }
    }

    /**
     * @brief Get the address of a sample based on its sample id.
     *
     * Internal method required to convert a Loan back to a SamplePtr.
     *
     * @todo
     * This is required because Loan doesn't store SamplePtrs.
     * Change Loan to store SamplePtrs, which can be released for reusage?
     * Then we still need to modify where the SamplePtr points to, though.
     */
    size_t getAddress(SampleId sampleId) const
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        By means of an mmap() call, a typed memory was created in the sampleStorage object, which is represented by a
        void*. This memory can be accessed via the get() method, where samples have been stored. The type T represents
        a generic sample type, e.g. a DataContainer< ... >. idx * stride_ calculates the address in the memory at which
        the sample to be accessed is stored. The variable stride_ contains the "aligned" size of the type T. The correct
        alignment is calculated in the method adjustStride(), whereby no errors occur.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "A newly calculated sample address can be accessed as type T. See rationale.", true) */
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around and data loss because there is no case the arg is over the max of size_t.
        return reinterpret_cast<size_t>(sampleStorage_.get()) + sampleId * stride_;
        // clang-format on
    }

    /** @brief Return the capacity of the sample storage in Bytes. */
    size_t capacity() const
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return stride_ * sampleSlots_;
        // clang-format on
    }

    /** @brief Return the current size of the pool (as no. of available samples). */
    size_t size() const
    {
        return freeList_.size();
    }

private:
    /** @brief The sample storage in shared memory. */
    shmem::Mapping sampleStorage_{};
    /** @brief The free list. */
    Fifo freeList_;
    /** @brief The size per element. */
    size_t stride_;
    /** @brief The number of slots. */
    size_t sampleSlots_;
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_SAMPLEPOOL_HPP
