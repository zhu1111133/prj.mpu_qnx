//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @brief thread safe singleton to track calls to operator new and delete

#ifndef ARA_CORE_INTERNAL_ALLOCHELPERS_H_
#define ARA_CORE_INTERNAL_ALLOCHELPERS_H_

#include <atomic>
#include <cstdlib>
#include <new>

class NewDeleteCallCounter {
   public:
    static NewDeleteCallCounter& Get() {
        static NewDeleteCallCounter counter{};
        return counter;
    }
    void ResetCounter() {
        calls_to_new_counter_ = 0;
        calls_to_delete_counter_ = 0;
    }

    void CountAllocation() {
        ++calls_to_new_counter_;
    }

    void CountDeallocation() {
        ++calls_to_delete_counter_;
    }

    std::size_t AllocationCount() const {
        return calls_to_new_counter_;
    }

    std::size_t DeallocationCount() const {
        return calls_to_delete_counter_;
    }

   private:
    std::atomic<std::size_t> calls_to_new_counter_;
    std::atomic<std::size_t> calls_to_delete_counter_;
    NewDeleteCallCounter() : calls_to_new_counter_{0}, calls_to_delete_counter_{0} {
    }
};

// Global replacements of all operator new and operator delete as per c++14
void* operator new(std::size_t size) {
    NewDeleteCallCounter::Get().CountAllocation();
    return std::malloc(size);
}

void* operator new[](std::size_t size) {
    return ::operator new(size);
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void operator delete(void* ptr) noexcept {
    NewDeleteCallCounter::Get().CountDeallocation();
    std::free(ptr);
}

void operator delete[](void* ptr) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept {
    ::operator delete[](ptr);
}

void operator delete(void* ptr, std::size_t) noexcept {
    ::operator delete(ptr);
}

void operator delete(void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete[](ptr);
}

#endif  // ARA_CORE_INTERNAL_ALLOCHELPERS_H_
