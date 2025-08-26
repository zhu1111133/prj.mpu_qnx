// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// @copyright (c) [2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#ifndef ARA_CORE_EXCEPTION_MEM_POOL_H_
#define ARA_CORE_EXCEPTION_MEM_POOL_H_

#include <bitset>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <mutex>

#include "internal/constants.h"

namespace {

std::mutex g_exception_mutex{};

class ExceptionPool final {
   public:
    ExceptionPool(const ExceptionPool &) = delete;
    ExceptionPool &operator=(const ExceptionPool &) = delete;
    ExceptionPool(ExceptionPool &&) = delete;
    ExceptionPool &operator=(ExceptionPool &&) = delete;

    inline ExceptionPool() noexcept {
        std::lock_guard<std::mutex> guard{g_exception_mutex};

        (void)std::memset(&exceptions_, 0, ara::core::internal::buffer_size * ara::core::internal::number_exceptions);

    }

    inline ~ExceptionPool() {
        std::lock_guard<std::mutex> guard{g_exception_mutex};

        for (std::size_t i = 0UL; i < ara::core::internal::number_exceptions; i++) {
            occupation_list_[i] = false;
        }
    }

    void *allocate(std::size_t thrown_size) {
        std::lock_guard<std::mutex> guard{g_exception_mutex};

        if (thrown_size > ara::core::internal::buffer_size) {
            std::cerr << "Allocated exception size too large" << std::endl;
            std::terminate();
        }
        if (lowest_unoccupied_idx_ >= ara::core::internal::number_exceptions) {
            std::cerr << "Reserved memory for exceptions is exhausted" << std::endl;
            std::terminate();
        } else {
            std::size_t idx = lowest_unoccupied_idx_;
            lowest_unoccupied_idx_++;
            while ((lowest_unoccupied_idx_ < ara::core::internal::number_exceptions) &&
                   (occupation_list_[lowest_unoccupied_idx_])) {
                ++lowest_unoccupied_idx_;
            }
            occupation_list_[idx] = true;
            nr_occupied_segments_++;
            return static_cast<void *>(exceptions_[idx]);
        }
    }

    void deallocate(void *exception_ptr) {
        std::lock_guard<std::mutex> guard{g_exception_mutex};

        if ((std::uintptr_t(exception_ptr) < std::uintptr_t(exceptions_)) ||
            (std::uintptr_t(exception_ptr) >=
             std::uintptr_t(exceptions_) + ara::core::internal::buffer_size * ara::core::internal::number_exceptions) ||
            ((std::uintptr_t(exception_ptr) - std::uintptr_t(exceptions_)) % ara::core::internal::buffer_size != 0UL)) {
            std::cerr << "Trying to free exception from wrong pool; possible memory leak" << std::endl;
            std::terminate();
        }

        (void)std::memset(exception_ptr, 0, ara::core::internal::buffer_size);
        std::size_t idx = static_cast<std::size_t>((std::ptrdiff_t(exception_ptr) - std::ptrdiff_t(exceptions_))) /
                          ara::core::internal::buffer_size;
        occupation_list_[idx] = false;
        if (idx < lowest_unoccupied_idx_) {
            lowest_unoccupied_idx_ = idx;
        }
        nr_occupied_segments_--;

    }

    inline std::size_t used_segments() const noexcept {
        std::lock_guard<std::mutex> guard{g_exception_mutex};

        return nr_occupied_segments_;
    }

   private:
    std::uint8_t exceptions_[ara::core::internal::number_exceptions][ara::core::internal::buffer_size];
    std::bitset<ara::core::internal::number_exceptions> occupation_list_{};
    std::size_t lowest_unoccupied_idx_{0UL};
    std::size_t nr_occupied_segments_{0UL};
};

}  // namespace

namespace ara {
namespace core {

static ExceptionPool g_exception_pool{};

extern std::size_t get_exception_pool_used_segments();
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_EXCEPTION_MEM_POOL_H_
