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

/// @file scanner.h
/// @brief
//==============================================================================================

#ifndef ARA_CORE_INIT_SCANNER_H_
#define ARA_CORE_INIT_SCANNER_H_

#include <ara/core/initialization.h>
#include "SysCalls.h"

namespace ara {
namespace core {
namespace init {

/**
 * @brief Class used to store init and deinit function pointers.
 *
 * Objects of this type are created by the Scanner while searching for the (De)Init
 * Interface.
 **/
class DeInitFunc {
   public:
    using InitFn = InitializationFunc;
    using DeinitFn = DeinitializationFunc;

    DeInitFunc(InitFn init, DeinitFn deinit) : _init{init}, _deinit{deinit} {};

    // Function pointers
    InitFn _init;
    DeinitFn _deinit;
};

bool operator==(const DeInitFunc& lhs, const DeInitFunc& rhs);
bool operator!=(const DeInitFunc& lhs, const DeInitFunc& rhs);

/**
 * @brief Locates all (De)Initialization interfaces in the process
 *
 * This is done by scanning for the symbols defined in the Interface in the
 * loaded shared libraries.
 **/
class Scanner {
   public:
    Scanner(const char* init_symbol, const char* deinit_symbol)
        : init_symbol_{init_symbol}, deinit_symbol_{deinit_symbol}, shared_libraries_{}, funcs_{} {
    }

    // Search shared object symbols
    Result<void> lookup();
    ara::core::Vector<init::DeInitFunc> && GetDeInitFunctions();

   private:
    std::int32_t store_init_deinit(void* handle); 
    std::int32_t access_shared_library(const ara::core::String &shared_library_name);
    static int dl_callback(ara::core::internal::DlPhdrInfo * info, size_t, void* data);

    // These symbols are used via dlsym to locate the functions in the shared lib
    const char* init_symbol_;
    const char* deinit_symbol_;
    ara::core::Vector<ara::core::String> shared_libraries_;
    // This is a vector for storing symbols within shared object, which is handled by dlsym.
    // dl_callback_common() checks for symbols that are already used.
    ara::core::Vector<init::DeInitFunc> funcs_;
};

}  // namespace init
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INIT_SCANNER_H_
