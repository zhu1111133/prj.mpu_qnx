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

/// @file scanner.cpp
/// @brief
//==============================================================================

#ifdef __QNX__
#include <dlfcn.h>
#include <sys/link.h>

#include <cstring>
#else  // linux
#include <link.h>

#include <cstring>
#endif  // __QNX__

#include <ara/core/core_error_domain.h>

#include "init/scanner.h"

namespace ara {
namespace core {
namespace init {

bool operator<(const DeInitFunc& lhs, const DeInitFunc& rhs) {
    return reinterpret_cast<void*>(lhs._init) < reinterpret_cast<void*>(rhs._init);
}

static int dl_callback_common(void* handle, Scanner* scanner) {
    void* init_sym = dlsym(handle, scanner->_init_symbol);
    if (init_sym != nullptr) {
        void* deinit_sym = dlsym(handle, scanner->_deinit_symbol);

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

        (void)scanner->_funcs.insert(DeInitFunc(init_fn, deinit_fn));
    }

    return 0;
}

#ifdef __QNX__
static int dl_callback(const struct dl_phdr_info* info, size_t size, void* data) {
    (void)size;
    auto scanner = static_cast<Scanner*>(data);

    int mode = static_cast<int>(static_cast<unsigned>(RTLD_GROUP) | static_cast<unsigned>(RTLD_LAZY));

    void* hndl = dlopen(info->dlpi_name, mode);

    // main under QNX
    if (hndl == nullptr) {
        return 0;
    }

    return dl_callback_common(hndl, scanner);
}
#else
static int dl_callback(struct dl_phdr_info* info, size_t size, void* data) {
    (void)size;
    auto scanner = static_cast<Scanner*>(data);

    // main under QNX
    if (strlen(info->dlpi_name) == 0) {
        return 0;
    }

    int mode = RTLD_LAZY;
    void* hndl = dlopen(info->dlpi_name, mode);
    int result = dl_callback_common(hndl, scanner);
    dlclose(hndl);
    return result;
}
#endif  // __QNX__

Result<void> Scanner::lookup() {
    int ec = dl_iterate_phdr(dl_callback, this);
    if (ec != 0) {
        return Result<void>(ErrorCode(CoreErrc::kInvalidArgument, ec));
    }

    return {};
}

}  // namespace init
}  // namespace core
}  // namespace ara
