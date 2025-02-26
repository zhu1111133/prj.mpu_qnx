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

/// @file initialization.h
/// @brief global initialization and shutdown functions that initialize resp. deinitialize data structures
/// and threads of the AUTOSAR Runtime for Adaptive Applications.
//==========================================================================================================

#ifndef ARA_CORE_INITIALIZATION_H_
#define ARA_CORE_INITIALIZATION_H_

#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "ara/core/string.h"

// Shared objects that shall be initialized/deinitialized are supposed to offer functions with the following signatures:
// extern "C" void ara_core_fcinit(
//      ara::core::Set<ara::core::String> *features,
//      ara::core::Result<ara::core::InitializationStatus> *result);
// extern "C" void ara_core_fcdeinit(
//      ara::core::Result<ara::core::InitializationStatus> *result);

namespace ara {
namespace core {

enum class InitializationStatus : ErrorDomain::CodeType { DONE, DEP_NEEDED };

/// @brief An enumeration with errors that can occur within the Initialization Framework
///
/// These error codes do not belong to an error domain by design
enum class CoreInitErrc : ErrorDomain::SupportDataType {
    kInitializationFuncError = 2000,        ///< error in dynamic library initialization function
    kInitDependencyResolutionError = 2001,  ///< error while resolving dependencies (i.e. circular dependencies)
    kInitDlIterateCallbackError = 2002,     ///< error while searching for init function symbols (dl_iterate_phdr)
    kInitDeinitNotFound = 2003,             ///< found only init, but not deinit symbols
};

using InitializationFunc = void (*)(ara::core::Vector<ara::core::String>*,
                                    ara::core::Result<ara::core::InitializationStatus>*);
using DeinitializationFunc = void (*)(ara::core::Result<void>*);

/// @brief Triggers the initialization of the AUTOSAR Adaptive (ARA) Framework.
///
/// Prior to this call, interaction with ARA middleware services is typically not allowed -
/// one definite exception being the CORE data-types provided as part of this module
/// AdaptivePlatformCore, which can be used independent of initialization.
/// Please refer to the product documentation for a more detailed overview on such exceptions.
///
/// @note It is strongly recommended to make this call in a place where it is guaranteed
///       that static initialization has been completed e.g: The first call within the
///       main() function of an application.
///
/// @returns a Result with an error code, in case an error occurred
///
/// @traceid{SWS_CORE_10001}
Result<void> Initialize() noexcept;

/// @brief Triggers the shutdown of the AUTOSAR Adaptive (ARA) Framework.
///
/// After this call, interaction with ARA middleware services is typically not allowed -
/// one definite exception being the CORE data-types provided as part of this module
/// AdaptivePlatformCore, which can be used independent of de-initialization.
/// Please refer to the product documentation for a more detailed overview on such exceptions.
///
/// @warning As a prerequisite to calling this API, it is expected that the use of ARA interfaces
///          has been completed (with the above stated exceptions)
///
/// @note It is strongly recommended to make this call in a place where it is guaranteed that the
///       static initialization has completed and destruction of statically initialized data has
///       not yet started e.g: As the final call in the main() function of an application.
///
/// @returns a Result with an error code, in case an error occurred
///
/// @artraceid{SWS_CORE_10002}
Result<void> Deinitialize() noexcept;

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INITIALIZATION_H_
