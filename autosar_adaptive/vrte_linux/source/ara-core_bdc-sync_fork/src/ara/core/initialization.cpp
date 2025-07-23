//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file initialization.cpp
/// @brief
//==============================================================================

#include <ara/core/initialization.h>

#include <memory>
#include <mutex>

#include "init/resolver.h"
#include "init/scanner.h"

namespace ara {
namespace core {
namespace init {

/**
 * @brief Manages the init/deinit state.
 *
 * The (De)Init API uses this singleton to ensure thread safety, handle multiple
 * invocations and to store the deinitialization function list.
 **/
class Manager {
   public:
    Manager(const Manager& other) = delete;
    void operator=(const Manager&) = delete;

    static std::shared_ptr<Manager> instance() {
        std::lock_guard<std::mutex> lock(instance_mutex_);
        if (!instance_) {
            instance_.reset(new Manager());
        }
        return instance_;
    }

    // TODO: WI 34852
    // this should be removed and the UTs using it should be
    // refactored. Refactoring the UTs should also allow us
    // to make the Manager ctor private instead of protected.
    static void setInstance(Manager* mgr) {
        instance_.reset(mgr);
    }

    void initialize(init::Scanner& scanner) {
        init_rt_ = scanner.lookup();

        if (!init_rt_.HasValue()) {
            return;
        }

        ara::core::Set<ara::core::String> features;
        init_rt_ = resolver_.initialize_ara_apis(scanner._funcs, features);
        is_initialized_ = init_rt_.HasValue();
    }

    void deinitialize() {
        deinit_rt_ = resolver_.deinitialize_ara_apis();
        is_initialized_ = false;
    }

    bool isInitialized() const {
        return is_initialized_;
    }

    void resetState() {
        is_initialized_ = false;
        init_rt_ = ara::core::Result<void>::FromValue();
        deinit_rt_ = ara::core::Result<void>::FromValue();
    }

    void lock() {
        mutex_.lock();
    }

    void unlock() {
        mutex_.unlock();
    }

    Result<void> init_rt_;
    Result<void> deinit_rt_;
    std::mutex mutex_;

    static std::mutex instance_mutex_;
    static std::shared_ptr<Manager> instance_;

   protected:
    Manager() : resolver_() {
    }

   private:
    Resolver resolver_;
    bool is_initialized_ = false;
};

std::mutex Manager::instance_mutex_;
std::shared_ptr<Manager> Manager::instance_;

}  // namespace init

/// @traceid{SWS_CORE_10001}
Result<void> Initialize() noexcept {
    auto im = init::Manager::instance();

    std::lock_guard<init::Manager> mg_lock(*im);
    // no init if deinit has previously failed
    if (!im->deinit_rt_.HasValue()) {
        return im->deinit_rt_;
    }

    if (!im->isInitialized()) {
        init::Scanner sc{"ara_core_fcinit", "ara_core_fcdeinit"};
        // this call will modify im->init_rt_
        im->initialize(sc);
    }

    return im->init_rt_;
}

/// @traceid{SWS_CORE_10002}
Result<void> Deinitialize() noexcept {
    auto im = init::Manager::instance();

    std::lock_guard<init::Manager> mg_lock(*im);

    // no deinit if deinit has previously failed
    if (!im->deinit_rt_.HasValue()) {
        return im->deinit_rt_;
    }

    if (im->isInitialized()) {
        // this call will modify im->deinit_rt_
        im->deinitialize();
    }

    auto result = im->deinit_rt_;

    if (result.HasValue()) {
        im->resetState();
    }

    return result;
}

}  // namespace core
}  // namespace ara
