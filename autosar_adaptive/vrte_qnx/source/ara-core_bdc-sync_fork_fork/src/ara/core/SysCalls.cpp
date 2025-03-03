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

#include "SysCalls.h"

namespace ara {
namespace core {
namespace internal {

void *OsDlopen(const char *filename, int flag) {
    return dlopen(filename, flag);
}

void *OsDlsym(void *handle, const char *symbol) {
    return dlsym(handle, symbol);
}

int OsDlclose(void *handle) {
    return dlclose(handle);
}

int OsDlIteratePhdr(DlIteratePhdr callback, void *data) {
    return dl_iterate_phdr(callback, data);
}

#ifdef __QNX__
/// @brief dlopen flags definition
const int g_osDlopenOpenMode{RTLD_GROUP | RTLD_LAZY};
#else
const int g_osDlopenOpenMode{RTLD_LAZY};
#endif

} // namespace internal
} // namespace core
} // namespace ara
