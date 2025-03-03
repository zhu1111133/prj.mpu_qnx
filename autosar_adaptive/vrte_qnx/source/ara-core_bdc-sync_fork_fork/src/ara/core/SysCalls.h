//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file SysCalls.h
/// @brief System call wrapper
/// abstraction is required for testability
//==============================================================================================

#ifndef ARA_CORE_INTERNAL_SYSCALLS_H_
#define ARA_CORE_INTERNAL_SYSCALLS_H_

#ifdef _QNX_SOURCE
#include <sys/link.h>
#endif  // _QNX_SOURCE

#ifdef _GNU_SOURCE
#include <link.h>
#endif  // _GNU_SOURCE

#include <dlfcn.h>

namespace ara {
namespace core {
namespace internal {

//  programming interface to dynamic linking loader
#ifdef __QNX__

/// @brief dlopen flags
extern const int g_osDlopenOpenMode;

/// @brief DlPhdrInfo
using DlPhdrInfo = const struct dl_phdr_info;

/// @brief DlPhdrInfo
using DlIteratePhdr = Dl_Iterate_Phdr_t;

#else

/// @brief dlopen
extern const int g_osDlopenOpenMode;

/// @brief DlPhdrInfo
using DlPhdrInfo = struct dl_phdr_info;

/// @brief DlIteratePhdr
using DlIteratePhdr = int (*)(DlPhdrInfo *, size_t, void *);

#endif 

/// @brief Calls dlopen
/// @param filename as the variant specific dlopen call
/// @param flag as the variant specific dlopen call
/// @return as the variant specific dlopen call
void *OsDlopen(const char *filename, int flag);

/// @brief Calls dlsym
/// @param handle as the variant specific dlsym call
/// @param symbol as the variant specific dlsym call
/// @return as the variant specific dlsym call
void *OsDlsym(void *handle, const char *symbol);

/// @brief Calls dlclose
/// @param handle as the variant specific dlclose call
/// @return as the variant specific dlclose call
int OsDlclose(void *handle);

/// @brief Calls dl_iterate_phdr
/// @param callback as the variant specific dl_iterate_phdr call
/// @param data as the variant specific dl_iterate_phdr call
/// @return as the variant specific dl_iterate_phdr call
int OsDlIteratePhdr(DlIteratePhdr callback, void *data);

} // namespace internal
} // namespace core
} // namespace ara

#endif  // ARA_CORE_INTERNAL_SYSCALLS_H_