//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

/// @file resolver.cpp
/// @brief
//==============================================================================

#include "init/resolver.h"
#include <ara/core/core_error_domain.h>
#include <ara/core/initialization.h>
#include <iostream>

namespace ara {
namespace core {
namespace init {

Result<void> Resolver::initialize_ara_apis(Vector<DeInitFunc>&& init_funcs) {
    std::size_t all;
    std::size_t deferred{0UL};

    // clear features vector in case of 
    // re-initialization 
    features_.clear();

    do {
        all = init_funcs.size();

        auto it = init_funcs.begin();
        while (it != init_funcs.end()) {
            Result<InitializationStatus> init_status{InitializationStatus::DONE};
            // calls ara_core_fcinit functions 
            (it->_init)(&features_, &init_status);

            if (init_status.HasValue() == false) {
                return Result<void>(init_status.Error());
            }
            switch (init_status.Value()) {
                case InitializationStatus::DONE:
                    // if duplicates exist, then call Abort
                    std::sort(features_.begin(), features_.end());
                    if (std::adjacent_find(features_.begin(), features_.end()) != features_.end()) {
                        ara::core::String str_duplicate{
                            ara::core::String("[core-types][Initialization-Framework][FATAL] Duplicate '") +
                            features_.back() +
                            ara::core::String("' shared object was added to the features-vector, aborting!")};
                        Abort(str_duplicate.c_str());
                    }
                    if (features_.size() > 0U) {
                        std::cout << "[core-types][Initialization-Framework][INFO] '" << features_.back()
                                  << "' shared object was added to the features-vector." << std::endl;
                    }
                    if (it->_deinit != nullptr) {
                        deinit_funcs_.push_back(it->_deinit);
                    }
                    // coverity[autosar_cpp14_a23_0_1_violation:FALSE] "it" is explicitly cast to const_iterator, see PWI 54112.
                    it = init_funcs.erase(static_cast<Vector<DeInitFunc>::const_iterator>(it));
                    break;
                case InitializationStatus::DEP_NEEDED:
                    deferred++;
                    it++;
                    break;
                default:
                    return Result<void>(
                        ErrorCode(CoreErrc::kInvalidArgument,
                                  static_cast<ErrorDomain::SupportDataType>(CoreInitErrc::kInitializationFuncError)));
            }
        }
        if (init_funcs.size() == 0UL) {
            return {};
        }
    } while (deferred < all);
    return Result<void>(ErrorCode(CoreErrc::kInvalidArgument, static_cast<ErrorDomain::SupportDataType>(
                                                                  CoreInitErrc::kInitDependencyResolutionError)));
}

Result<void> Resolver::deinitialize_ara_apis() {
    for (auto it = deinit_funcs_.crbegin(); it != deinit_funcs_.crend(); it++) {
        Result<void> rt{};
          // calls ara_core_fcdeinit functions 
        (*it)(&rt);

        if (!rt.HasValue()) {
            return rt;
        }
    }
    deinit_funcs_.clear();
    return {};
}

}  // namespace init
}  // namespace core
}  // namespace ara
