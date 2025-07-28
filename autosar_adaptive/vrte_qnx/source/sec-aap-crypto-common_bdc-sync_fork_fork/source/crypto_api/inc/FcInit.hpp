/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_FC_INIT_HPP
#define CRYPTO_API_INC_FC_INIT_HPP

#include <ara/core/initialization.h>

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result);

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result);

#endif
