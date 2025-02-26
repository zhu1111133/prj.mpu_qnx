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

/// @file scanner.h
/// @brief
//==============================================================================

#ifndef ARA_CORE_INIT_SCANNER_H_
#define ARA_CORE_INIT_SCANNER_H_

#include <ara/core/initialization.h>

#include <set>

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

bool operator<(const DeInitFunc& lhs, const DeInitFunc& rhs);

/**
 * @brief Locates all (De)Initialization interfaces in the process
 *
 * This is done by scanning for the symbols defined in the Interface in the
 * loaded shared libraries.
 **/
class Scanner {
   public:
    Scanner(const char* init_symbol, const char* deinit_symbol)
        : _init_symbol{init_symbol}, _deinit_symbol{deinit_symbol} {
    }

    // Search shared object symbols
    Result<void> lookup();

    // These symbols are used via dlsym to locate the functions in the shared lib
    const char* _init_symbol;
    const char* _deinit_symbol;

    // This is a set, because dlsym with an handle not only returns handles to
    // symbols within the object, but also symbols used by the object.
    // e.g. malloc would be a symbol nearly everywhere, but the function would
    // only be in libc.so
    ara::core::Set<init::DeInitFunc> _funcs{};
};

}  // namespace init
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INIT_SCANNER_H_
