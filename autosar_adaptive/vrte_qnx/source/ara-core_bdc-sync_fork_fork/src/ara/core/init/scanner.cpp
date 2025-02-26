//==============================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) [2021-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file scanner.cpp
/// @brief
//==============================================================================================

#include <cstring>

#include "SysCalls.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/vector.h"
#include "init/scanner.h"

using ara::core::internal::OsDlsym;
using ara::core::internal::OsDlopen;
using ara::core::internal::OsDlclose;
using ara::core::internal::OsDlIteratePhdr;
using ara::core::internal::DlPhdrInfo;
using ara::core::internal::g_osDlopenOpenMode;

namespace ara {
namespace core {
namespace init {

bool operator==(const DeInitFunc& lhs, const DeInitFunc& rhs) {
    return (lhs._init == rhs._init);
}

bool operator!=(const DeInitFunc& lhs, const DeInitFunc& rhs) {
    return !(lhs == rhs);
}

std::int32_t Scanner::store_init_deinit(void* handle) {
    // dlsym with an opaque handle not only returns handles to
    // symbols within the object, but also symbols used by the object.
    // e.g. malloc would be a symbol nearly everywhere, but the function would
    // only be in libc.so
    void* init_sym{OsDlsym(handle, init_symbol_)};
    if (init_sym != nullptr) {
        void* deinit_sym{OsDlsym(handle, deinit_symbol_)};
        if (deinit_sym == nullptr) {
            return static_cast<ErrorDomain::SupportDataType>(CoreInitErrc::kInitDeinitNotFound);
        }

        static_assert(sizeof(DeInitFunc::InitFn) == sizeof(init_sym),
                      "Size of DeInitFunc::InitFn and init_sym must be equal");
        static_assert(sizeof(DeInitFunc::DeinitFn) == sizeof(deinit_sym),
                      "Size of DeInitFunc::DeinitFn and deinit_sym must be equal");

        DeInitFunc::InitFn init_fn;
        (void)std::memcpy(&init_fn, &init_sym, sizeof(init_fn));

        DeInitFunc::DeinitFn deinit_fn;
        (void)std::memcpy(&deinit_fn, &deinit_sym, sizeof(deinit_fn));
        
        auto it{std::find(funcs_.begin(), funcs_.end(), DeInitFunc(init_fn, deinit_fn))};
        if (it == funcs_.end()) {
            (void)funcs_.push_back(DeInitFunc(init_fn, deinit_fn));
        }
    }

    return 0;
}

std::int32_t Scanner::access_shared_library(const ara::core::String& shared_library_name) {
    void* hndl{OsDlopen(shared_library_name.c_str(), g_osDlopenOpenMode)};  
    if (hndl == nullptr) {
        return 0;
    }
    int result{store_init_deinit(hndl)};
    (void)OsDlclose(hndl);
    return result;
}

int Scanner::dl_callback(ara::core::internal::DlPhdrInfo * info, size_t, void* data) {
    if (info == nullptr) {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        ara::core::Abort("[core-types][Initialization-Framework][FATAL] dl_callback(): info is nullptr");
    }
    if(data == nullptr) {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs.
        ara::core::Abort("[core-types][Initialization-Framework][FATAL] dl_callback(): data is nullptr");
    }
    Scanner* scanner{static_cast<Scanner*>(data)};
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior. Program is terminated if a non-recoverable error condition occurs. 
    scanner->shared_libraries_.push_back(ara::core::String(info->dlpi_name));
    return 0;
}

Result<void> Scanner::lookup() {
    (void)OsDlIteratePhdr(dl_callback, this);
    for (auto& it : shared_libraries_) {
        std::int32_t ec{access_shared_library(it)};
        if (ec != 0) {
            return Result<void>(ErrorCode(CoreErrc::kInvalidArgument, ec));
        }
    }
    return {};
}

ara::core::Vector<init::DeInitFunc> && Scanner::GetDeInitFunctions() {
    return std::move(funcs_);
}

}  // namespace init
}  // namespace core
}  // namespace ara
