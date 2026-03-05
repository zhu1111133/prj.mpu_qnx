// ========================================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------------------
// (c) [2024-2025] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// ========================================================================================================

/// @file self_managed_resource.h
/// @brief Provides a memory resource that keeps itself alive as long as there are still allocated objects.
// ========================================================================================================

#ifndef ARA_CORE_PMR_SELF_MANAGED_RESOURCE_H_
#define ARA_CORE_PMR_SELF_MANAGED_RESOURCE_H_

#include <memory>

#include "ara/core/pmr/safe_memory_resource.h"

namespace ara {
namespace core {
namespace pmr {

/// @brief A memory resource that manages its own memory pool.
///        This is a thread-safe wrapper around the safe_memory_resource.
///        Instances of this resource can only be created by calling the static CreateInstance method,
///        which returns a shared pointer to the new instance. The memory resource will stay alive until
///        trigger_cleanup() is called and all memory has been deallocated.
/// @attention After trigger_cleanup() has been called, no new objects may be allocated using this resource.
///            Any allocation attempts after trigger_cleanup() will result in an abort.
class self_managed_resource final : public memory_resource, public std::enable_shared_from_this<self_managed_resource> {
   public:
    self_managed_resource() = delete;
    self_managed_resource(const self_managed_resource&) = delete;
    self_managed_resource& operator=(const self_managed_resource&) = delete;
    self_managed_resource(self_managed_resource&&) = delete;
    self_managed_resource& operator=(self_managed_resource&&) = delete;
    ~self_managed_resource() override = default;

    /// @brief Create a new instance of the self managed resource with a memory pool of the given size.
    ///        This is the only way to create a new instance of the self managed resource.
    /// @param size The size of the memory pool.
    /// @return A shared pointer to the new instance of the self managed resource or a nullptr if creation failed.
    /// @attention Interaction with the memory resource is only allowed through the shared pointer,
    ///            with the one exception of passing the raw pointer to a polymorphic_allocator.
    static std::shared_ptr<self_managed_resource> CreateInstance(std::size_t size) {
        try {
            // RULECHECKER_comment(1, 1, check_new_operator, "This function shall be called before kRunning", true)
            std::shared_ptr<self_managed_resource> res{new self_managed_resource(size)};
            res->set_shared_ptr();
            return res;
        } catch (...) {
            std::fprintf(
                stderr,
                "[core-types][self_managed_resource][WARN] CreateInstance(): Failed to create memory resource\n");
            return nullptr;
        }
    }

    /// @brief Flag the memory resource for deletion. As soon as the memory resource is not used anymore,
    /// it will be deleted.
    /// @attention After this function has been called, allocations are not allowed anymore.
    ///            Any subsequent call to allocate() will result in an abort.
    /// @warning This function must be called explicitly by the user. Failure to do so will lead to
    ///          memory leaks.
    void trigger_cleanup() {
        mutex_.lock();

        can_be_deleted_ = true;

        if (mem_res_.memory_in_use() == 0UL) {
            mutex_.unlock();
            self_ptr_.reset();
            return;
        }
        mutex_.unlock();
    }

    /// @brief  Returns the amount of unused memory available for allocation in bytes
    /// @return unused memory in bytes
    std::size_t unused_memory() const {
        std::lock_guard<ara::core::extension::Mutex> lock(mutex_);
        return mem_res_.unused_memory();
    }

    /// @brief Returns the amount of used memory in bytes
    /// @return used memory in bytes
    std::size_t memory_in_use() const {
        std::lock_guard<ara::core::extension::Mutex> lock(mutex_);
        return mem_res_.memory_in_use();
    }

    /// @brief Tests whether the allocation will be successful or not
    /// @param size bytes to allocate
    /// @return true if the allocation will be successful, otherwise false
    bool probe_allocation(std::size_t size) const {
        std::lock_guard<ara::core::extension::Mutex> lock(mutex_);
        if (can_be_deleted_) {
            return false;
        }
        return mem_res_.probe_allocation(size);
    }

    /// @brief checks if the managed memory has been corrupted
    /// @return false if the memory is corrupted, otherwise true
    bool check_integrity() const {
        std::lock_guard<ara::core::extension::Mutex> lock(mutex_);
        return mem_res_.check_integrity();
    }

   private:
    explicit self_managed_resource(std::size_t mem_size)
        : memory_resource{},
          std::enable_shared_from_this<self_managed_resource>{},
          mem_res_{mem_size},
          self_ptr_{},
          mutex_{},
          can_be_deleted_{false} {
    }

    void set_shared_ptr() {
        self_ptr_ = shared_from_this();
    }

    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
        std::lock_guard<ara::core::extension::Mutex> lock(mutex_);

        if (can_be_deleted_) {
            Abort(
                "[core-types][pmr::self_managed_resource][FATAL] allocate() - Memory resource is already flagged to be deleted");
        }

        return mem_res_.allocate(bytes, alignment);
    }

    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
        mutex_.lock();

        mem_res_.deallocate(p, bytes, alignment);
        if (can_be_deleted_ && mem_res_.memory_in_use() == 0UL) {
            mutex_.unlock();
            self_ptr_.reset();
            return;
        }
        mutex_.unlock();
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }

    safe_memory_resource mem_res_;
    // The memory resource holds a shared pointer to itself to ensure that it is not deleted while it is still in use.
    // Only after all allocated memory has been deallocated and the memory resource is flagged for deletion (meaning that
    // no more allocation requests will occur) is it safe to delete the memory resource.
    std::shared_ptr<self_managed_resource> self_ptr_;
    mutable ara::core::extension::Mutex mutex_;
    bool can_be_deleted_;
};
}  // namespace pmr
}  // namespace core
}  // namespace ara

#endif
