/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "CryptoProviderRegistryFactory.hpp"

#include "CryptoProviderRegistry.hpp"

namespace ara
{
namespace crypto
{

ICryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static CryptoProviderRegistry r{};
    return r;
}

} // namespace crypto
} // namespace ara
