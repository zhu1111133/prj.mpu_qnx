//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_OBJECT_STORAGE_HPP
#define COM_UTILS_OBJECT_STORAGE_HPP

#include "ara/com/types.h"

#include <atomic>
#include <functional>
#include <type_traits>
#include <utility>

namespace com
{
namespace utils
{
/**
 * @brief Class to manage storage of deserialized objects (in order to avoid Heap usage).
 *
 * \remark This class does not protect against concurrent allocation. If a protection is desired, the user
 * must take care of this for calls to allocateFreeObject().
 */
template<size_t N, typename SampleType>
class ObjectStorage final
{
private:
    /**
     * @brief Structure that encapsulates the sample and the id.
     */
    // RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "The SampleInfo struct is needed and operated here.", true)
    struct SampleInfo
    {
        SampleType* sample;
        pipc::loan::SampleId id;
    };

public:
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;
    using LoanedPtr          = pipc::loan::LoanedSamplePtr<SampleType>;
    using StorageSlot        = typename std::aligned_storage<sizeof(SampleType), alignof(SampleType)>::type;
    static_assert(sizeof(StorageSlot) >= sizeof(SampleType), "StorageSlot must be big enough to hold a SampleType.");
    static_assert(alignof(StorageSlot) >= alignof(SampleType),
                  "StorageSlot align to at least the SampleType's alignment.");
    static_assert(N <= std::numeric_limits<pipc::loan::SampleId>::max(),
                  "Programming error. Object storage cannot contain more samples than maximum SampleId value.");

    /** @brief Default constructor. */
    ObjectStorage()
    {
        // Storage is empty in the beginning
        for (size_t i = 0UL; i < N; i++)
        {
            freearray_[i] = true;
        }
        used_ = 0U; // INVARIANT: Used is always equal to the number of false entries in freearray
    }

    /** @brief Copy constructor not allowed. */
    ObjectStorage(const ObjectStorage&) = delete;

    /** @brief Move constructor not allowed. */
    ObjectStorage(ObjectStorage&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~ObjectStorage() = default;

    /** @brief Copy assignment operator not allowed. */
    ObjectStorage& operator=(const ObjectStorage&) = delete;

    /** @brief Move assignment operator not allowed. */
    ObjectStorage& operator=(ObjectStorage&&) = delete;

    /** @brief Returns the amount of used slots. */
    size_t getUsed() const
    {
        return used_;
    }

    /** @brief Fetch a SampleAllocateePtr. */
    SampleAllocateePtr getSampleAllocateePtr()
    {
        SampleInfo sampleInfo = getSample();
        // Check availability
        if (sampleInfo.sample == nullptr)
        {
            return SampleAllocateePtr{};
        }

        using Deleter        = typename SampleAllocateePtr::deleter_type;
        using DeleterCommand = typename Deleter::Command;
        Deleter deleter{DeleterCommand::template create<decltype(&ObjectStorage::ResetAllocateeObject),
                                                        &ObjectStorage::ResetAllocateeObject>(*this),
                        sampleInfo.id};
        return SampleAllocateePtr{sampleInfo.sample, deleter};
    }

    /** @brief Fetch a LoanedPtr. */
    LoanedPtr getLoanedPtr()
    {
        SampleInfo sampleInfo = getSample();
        // Check availability
        if (sampleInfo.sample == nullptr)
        {
            return LoanedPtr{};
        }

        typename LoanedPtr::deleter_type deleter{&ObjectStorage::ResetLoanedObject,
                                                 this,
                                                 pipc::loan::LoanId{0U, sampleInfo.id}};
        return LoanedPtr{sampleInfo.sample, deleter};
    }

private:
    /**
     * @brief Static function used by SampleAllocateePtr Deleter.
     *
     * Will be called when the SampleAllocateePtr is deleted.
     *
     */
    static pipc::ReturnCode ResetAllocateeObject(ObjectStorage& obj, pipc::loan::SampleId sampleId)
    {
        obj.resetObject(sampleId);
        return pipc::ReturnCode::kOk;
    }

    /**
     * @brief Static function used by LoanedPtr Deleter.
     *
     * Will be called when the LoanedPtr is deleted.
     *
     */
    static void ResetLoanedObject(ObjectStorage* obj, pipc::loan::LoanId loanId)
    {
        if (obj != nullptr)
        {
            obj->resetObject(loanId.getSampleId());
        }
    }

    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The 'storage_'-member variable is an array of 'std::aligned_storage<sizeof(SampleType), alignof(SampleType)>::type'.
    The 'aligned_storage' type ensures the correct size and aligment.
    The object is valid since it has been constructed in getLoanedPtr() and getSampleAllocateePtr().
    The following reinterpret_casts are well defined.
    */

    /**
     * @brief Reset an object in the store using a SampleId.
     *
     * @note We need to call the destructor,
     * because the AllocateePtr will not call the SampleType destructor on destruction.
     */
    void resetObject(pipc::loan::SampleId sampleId)
    {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The general storage address is reinterpreted as a SampleType address. See rationale.", true)
        auto ptr{reinterpret_cast<SampleType*>(&storage_[static_cast<uint32_t>(sampleId)])};
        ptr->~SampleType();

        // Update management structure
        freearray_[sampleId] = true;
        static_cast<void>(used_.fetch_sub(1U, std::memory_order_release));
    }

    /**
     * @brief Gets a sample from the StorageSlot.
     *
     * If the storage is full, SampleInfo.sample will be nullptr.
     */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
    SampleInfo getSample()
    {
        if (used_.load(std::memory_order_acquire) == N)
        {
            return SampleInfo{nullptr, 0U};
        }

        // optimization possibility: start at the last allocated object and wrap around if needed
        pipc::loan::SampleId nextFree{0U};
        while (!freearray_[nextFree])
        {
            nextFree++;
        }

        // block the slot
        freearray_[nextFree] = false;
        // coverity[autosar_cpp14_a5_2_5_violation] The next free slot will be in array's limits, since the check is performed above (used_ == N)
        // coverity[cert_str31_c_violation] The array is large enough to accommodate the data, ensuring there is no risk of buffer overflow.
        // coverity[cert_str50_cpp_violation] The array is large enough to accommodate the data, ensuring there is no risk of buffer overflow.
        // coverity[overrun-buffer-arg:FALSE] The storage_ array is sized based on the template parameter N, and nextFree is guaranteed to be within bounds due to the checks performed in getSample().
        SampleType* sample = new (&storage_[nextFree]) SampleType;

        // Update amount
        static_cast<void>(used_.fetch_add(1U, std::memory_order_release));

        return SampleInfo{sample, nextFree};
    }

    // RULECHECKER_comment(1, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    StorageSlot storage_[N]{};   ///< The storage (an array of StorageSlot), one element should be always free
    bool freearray_[N]{};        ///< Markers for free slots per array position
    std::atomic<size_t> used_{}; ///< No. of currently used slots
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_OBJECT_STORAGE_HPP