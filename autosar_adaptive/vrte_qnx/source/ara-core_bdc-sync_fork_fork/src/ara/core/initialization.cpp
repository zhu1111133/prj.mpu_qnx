//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file initialization.cpp
/// @brief
//==============================================================================================

#include <ara/core/initialization.h>

#include <mutex>

#include "ara/core/extension/mutex.h"
#include "init/manager.h"

namespace ara {
namespace core {
namespace init {

extension::Mutex ara::core::init::Manager::instance_mutex_{};
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Constant initialization used as std::shared_ptr constructor is constexpr, see PWI 47611.", false);
std::shared_ptr<Manager> Manager::instance_{nullptr};

std::shared_ptr<Manager> Manager::instance(){
    std::lock_guard<extension::Mutex> lock{instance_mutex_};
    if (!instance_) {
        // RULECHECKER_comment(1, 1, check_new_operator, "make_shared() can not be used on this case for solving 18.5.2A Autosar rule, because the Manager constructor is private.", true)
        instance_.reset(new Manager());
    }
    return instance_;
}

void Manager::setInstance(Manager* mgr) {
    instance_.reset(mgr);
}

void Manager::initialize(init::Scanner& scanner) {
    init_rt_ = scanner.lookup();
    if (!init_rt_.HasValue()) {
        return;
    }
    init_rt_ = resolver_.initialize_ara_apis(scanner.GetDeInitFunctions());
    is_initialized_ = init_rt_.HasValue();
}

void Manager::deinitialize() {
    deinit_rt_ = resolver_.deinitialize_ara_apis();
    is_initialized_ = false;
}

bool Manager::isInitialized() const {
    return is_initialized_;
}

void Manager::resetState() {
    is_initialized_ = false;
    init_rt_ = ara::core::Result<void>::FromValue();
    deinit_rt_ = ara::core::Result<void>::FromValue();
}

void Manager::lock() {
    mutex_.lock();
}

void Manager::unlock() {
    mutex_.unlock();
}

Result<void> Manager::getInitResult(){
    return init_rt_;
}
    
Result<void> Manager::getDeInitResult(){
   return deinit_rt_;
}

Manager::Manager() : init_rt_{},deinit_rt_{},mutex_{},resolver_{}, is_initialized_{false} {
    
}

}  // namespace init

/// @traceid{SWS_CORE_10001}
Result<void> Initialize() noexcept {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    auto im = init::Manager::instance();

    std::lock_guard<init::Manager> mg_lock{*im};
    // no init if deinit has previously failed
    if (!im->getDeInitResult().HasValue()) {
        return im->getDeInitResult();
    }

    if (!im->isInitialized()) {
        init::Scanner sc{"ara_core_fcinit", "ara_core_fcdeinit"};
        // this call will modify im->init_rt_
        im->initialize(sc);
    }

    return im->getInitResult();
}

/// @traceid{SWS_CORE_10002}
Result<void> Deinitialize() noexcept {
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    auto im = init::Manager::instance();

    std::lock_guard<init::Manager> mg_lock{*im};

    // no deinit if deinit has previously failed
    if (!im->getDeInitResult().HasValue()) {
        return im->getDeInitResult();
    }

    if (im->isInitialized()) {
        // this call will modify im->deinit_rt_
        im->deinitialize();
    }

    auto result = im->getDeInitResult();

    if (result.HasValue()) {
        im->resetState();
    }

    return result;
}

}  // namespace core
}  // namespace ara
