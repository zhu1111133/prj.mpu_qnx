//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file resolcer.cpp
/// @brief
//==============================================================================

#include "init/resolver.h"

#include <ara/core/core_error_domain.h>
#include <ara/core/initialization.h>

namespace ara {
namespace core {
namespace init {

Result<void> Resolver::initialize_ara_apis(ara::core::Set<DeInitFunc>& init_funcs,
                                           ara::core::Set<ara::core::String>& features) {
    std::size_t all;
    std::size_t deferred = static_cast<std::size_t>(0);
    do {
        all = init_funcs.size();

        auto it = init_funcs.begin();
        while (it != init_funcs.end()) {
            Result<InitializationStatus> init_status{InitializationStatus::DONE};
            (it->_init)(&features, &init_status);

            if (init_status.HasValue() == false) {
                return Result<void>(init_status.Error());
            }

            switch (init_status.Value()) {
                case InitializationStatus::DONE:
                    if (it->_deinit != nullptr) {
                        _deinit_funcs.push_back(it->_deinit);
                    }
                    it = init_funcs.erase(it);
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
        if (init_funcs.size() == static_cast<std::size_t>(0)) {
            return {};
        }
    } while (deferred < all);
    return Result<void>(ErrorCode(CoreErrc::kInvalidArgument, static_cast<ErrorDomain::SupportDataType>(
                                                                  CoreInitErrc::kInitDependencyResolutionError)));
}

Result<void> Resolver::deinitialize_ara_apis() {
    for (auto it = _deinit_funcs.crbegin(); it != _deinit_funcs.crend(); it++) {
        Result<void> rt{};
        (*it)(&rt);

        if (!rt.HasValue()) {
            return rt;
        }
    }
    _deinit_funcs.clear();
    return {};
}

}  // namespace init
}  // namespace core
}  // namespace ara
