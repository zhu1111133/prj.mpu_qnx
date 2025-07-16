// @copyright 2024 DENSO CORPORATION.All rights reserved.

#ifndef CRYPTO_API_SRC_ACTUAL_INSTANCE_SPECIFIER_HPP
#define CRYPTO_API_SRC_ACTUAL_INSTANCE_SPECIFIER_HPP

#include "CryptoGlobalMemoryPool.hpp"
#include "ara/core/instance_specifier.h"

namespace ara
{
namespace crypto
{

core::Result<PmrString> CreateActualInstanceSpecifier(const core::InstanceSpecifier& ispec);

}
} // namespace ara

#endif
