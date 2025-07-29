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


/// @file manager.h
/// @brief
//==============================================================================

#ifndef ARA_CORE_INIT_MANAGER_H_
#define ARA_CORE_INIT_MANAGER_H_

#include <memory>

#include "ara/core/extension/mutex.h"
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
    Manager(Manager&& other) = delete;
    void operator=(Manager&&) = delete;
    virtual ~Manager() = default;

    static std::shared_ptr<Manager> instance();

    // TODO: WI 34852
    // this should be removed and the UTs using it should be
    // refactored. Refactoring the UTs should also allow us
    // to make the Manager ctor private instead of protected.
    static void setInstance(Manager* mgr);

    void initialize(init::Scanner& scanner);

    void deinitialize();

    bool isInitialized() const;

    void resetState();

    void lock();

    void unlock();

    Result<void> getInitResult();
    
    Result<void> getDeInitResult();
    
   private:
    Manager();
    Result<void> init_rt_;
    Result<void> deinit_rt_;
    static extension::Mutex instance_mutex_;
    extension::Mutex mutex_;
    Resolver resolver_;
    bool is_initialized_;
    static std::shared_ptr<Manager> instance_;
    
};

}  // namespace init
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INIT_MANAGER_H_
