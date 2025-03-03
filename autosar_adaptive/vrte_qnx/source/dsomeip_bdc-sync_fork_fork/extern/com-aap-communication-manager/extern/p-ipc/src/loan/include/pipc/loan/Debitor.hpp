//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LOAN_DEBITOR_HPP
#define PIPC_LOAN_DEBITOR_HPP

#include "AdjustStride.hpp"
#include "LoanId.hpp"
#include "LoanedSamplePtr.hpp"
#include "pipc/shmem/Mapping.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace loan
{
/**
 * @brief Debitor class for receiving loans.
 *
 * The debitor knows where to find the associated creditor's sample pointers in
 * shared memory. It can receive loan IDs and convert them to loaned sample
 * pointers for the user to work with.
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
 * the byte array `data` in memory presumably on a shared memory page.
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
 * least sizeof(T) by the sample-pool class and a debug message is issued that the stride value was overwritten
 * by this class.
 */
template<typename T>
class Debitor
{
    using TDeleter = typename LoanedSamplePtr<T>::deleter_type;

    static_assert(sizeof(T) >= alignof(T), "Check again what the compiler gives for sizeof and alignof..");

    /**
     * @brief Assert if the sample type is polymorphic (= uses a vtable).
     *
     * The samples are located in shared memory, so the use of sample classes
     * with vtables would point to a different memory location in another proc.
     * This assertion ensures that such a problem shows up on compile time.
     */
    static_assert(!std::is_polymorphic<T>::value, "Polymorphic sample types are not supported.");

public:
    /** @brief Default constructor. */
    Debitor() : stride_(calcStride<T>()), sampleSlots_(0)
    {
    }

    /** @brief Constructor with the given path, a custom stride and a custom no. of slots. */
    Debitor(utils::StringView path, size_t stride, size_t sampleSlots)
    {
        init(static_cast<utils::StringView>(path), stride, sampleSlots);
    }

    /** @brief Init the Debitor with the given path name & custom values for stride and no. of slots. */
    void init(utils::StringView path, size_t stride, size_t sampleSlots)
    {
        stride_ = adjustStride<T>(stride);
        sampleStorage_.setName(path);
        sampleSlots_ = sampleSlots;
    }

    /**
     * @brief Open the sample storage.
     *
     * @return True if opening was successful, false if not.
     */
    bool openSampleStorage()
    {
        PIPC_LOG_VERBOSE() << "Opening sample storage at path" << sampleStorage_.getName()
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
            return true;
        }
        else
        {
            PIPC_LOG_WARN() << "Debitor: Could not open sample storage " << sampleStorage_.getName()
                            << ", error: " << ToString(ret);
            return false;
        }
    }

    /** @brief closes the sample storage. */
    void closeSampleStorage()
    {
        PIPC_LOG_VERBOSE() << "Closing sample storage at path" << sampleStorage_.getName();
        sampleStorage_.close();
        return;
    }

    /** @brief Convert a Loan Id to a loaned sample pointer. */
    LoanedSamplePtr<T> getSamplePtr(const TDeleter& deleter) const
    {
        return LoanedSamplePtr<T>{getRawPtr(deleter.getLoanId()), deleter};
    }

    /** @brief Convert a Loan Id to a raw sample pointer. */
    T* getRawPtr(LoanId loanId) const
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "An address is interpreted as a size_t type in order to calculate a new address.", true) */
        // clang-format on
        size_t address = reinterpret_cast<size_t>(sampleStorage_.get());
        size_t idx     = loanId.getSampleId();
        if (EXPECT_UNLIKELY(!address || (idx >= sampleSlots_)))
        {
            return nullptr;
        }
        address += idx * stride_;
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        By means of an mmap() call, a typed memory was created in the sampleStorage object, which is represented by a
        void*. This memory can be accessed via the get() method, where samples have been stored. The type T represents
        a generic sample type, e.g. a DataContainer< ... >. idx * stride_ calculates the address in the memory at which
        the sample to be accessed is stored. The variable stride_ contains the "aligned" size of the type T. The correct
        alignment is calculated in the method adjustStride(), whereby no errors occur.
        */
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "A newly calculated sample address can be accessed as type T. See rationale.", true) */
        // clang-format on
        // coverity[autosar_cpp14_a4_7_1_violation] This address is designed as calculated correctly and data loss not happen.
        return reinterpret_cast<T*>(address);
    }

private:
    /** @brief The sample storage in shared memory. */
    shmem::Mapping sampleStorage_{};
    /** @brief The offset per slot in the sample storage. */
    size_t stride_{};
    /** @brief The number of slots. */
    size_t sampleSlots_{};
};

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_DEBITOR_HPP
