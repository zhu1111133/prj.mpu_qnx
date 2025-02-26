//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) [2021-2023] by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file resolver.h
/// @brief
//==============================================================================

#ifndef ARA_CORE_INIT_RESOLVER_H_
#define ARA_CORE_INIT_RESOLVER_H_

#include <ara/core/initialization.h>
#include <ara/core/vector.h>

#include "init/scanner.h"

namespace ara {
namespace core {
namespace init {

/**
 * @brief Resolves init dependencies and calls invokes (de)init functions
 *
 * The init functions are called until they all return true, an error occurs or
 * no progress was made after calling all remaining functions in sequence.
 * Deinitialization occurs in the reverse order as initialization.
 **/
class Resolver {
   public:
    Resolver() : deinit_funcs_{}, features_{} {};

    Result<void> initialize_ara_apis(ara::core::Vector<DeInitFunc>&& init_funcs);

    Result<void> deinitialize_ara_apis();

    private:
        ara::core::Vector<DeinitializationFunc> deinit_funcs_;
        ara::core::Vector<ara::core::String> features_;
};

}  // namespace init
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INIT_RESOLVER_H_
