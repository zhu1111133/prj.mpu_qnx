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

/// @file resolver.h
/// @brief
//==============================================================================

#ifndef ARA_CORE_INIT_RESOLVER_H_
#define ARA_CORE_INIT_RESOLVER_H_

#include <ara/core/initialization.h>
#include <ara/core/vector.h>

#include <set>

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
    Resolver() : _deinit_funcs{} {};

    Result<void> initialize_ara_apis(ara::core::Set<DeInitFunc>& init_funcs,
                                     ara::core::Set<ara::core::String>& features);

    Result<void> deinitialize_ara_apis();

    ara::core::Vector<DeinitializationFunc> _deinit_funcs;
};

}  // namespace init
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INIT_RESOLVER_H_
